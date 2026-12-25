//as an honest young man, i come forward to tell you that this file is pure ai slop. im not touching http with a 10 foot pole idc
#pragma once
//defs
#ifndef CPPHTTPLIB_OPENSSL_SUPPORT
#define CPPHTTPLIB_OPENSSL_SUPPORT
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
//win
#include <windows.h>
#include <winuser.h>

//libs
#include "http/httplib.h"

//bs
#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <queue>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>

namespace ntfy {

    struct Notification {
        std::string url;
        std::string message;
    };

    struct ParsedUrl {
        bool is_https = true;
        std::string host;
        int port = 443;
        std::string path = "/";
    };

    inline bool parse_url(std::string_view url, ParsedUrl& out) {
        constexpr std::string_view https_prefix = "https://";
        constexpr std::string_view http_prefix  = "http://";

        std::string_view rest;
        if (url.starts_with(https_prefix)) {
            out.is_https = true;
            out.port = 443;
            rest = url.substr(https_prefix.size());
        } else if (url.starts_with(http_prefix)) {
            out.is_https = false;
            out.port = 80;
            rest = url.substr(http_prefix.size());
        } else {
            return false;
        }

        const auto slash_pos = rest.find('/');
        std::string_view authority = (slash_pos == std::string_view::npos) ? rest : rest.substr(0, slash_pos);
        out.path = (slash_pos == std::string_view::npos) ? "/" : std::string(rest.substr(slash_pos));

        if (authority.empty()) {
            return false;
        }

        const auto colon_pos = authority.rfind(':');
        if (colon_pos != std::string_view::npos && authority.find(']') == std::string_view::npos) {
            out.host = std::string(authority.substr(0, colon_pos));
            const auto port_str = authority.substr(colon_pos + 1);
            int parsed_port = 0;
            for (char c : port_str) {
                if (c < '0' || c > '9') return false;
                parsed_port = parsed_port * 10 + (c - '0');
            }
            if (parsed_port <= 0 || parsed_port > 65535) return false;
            out.port = parsed_port;
        } else {
            out.host = std::string(authority);
        }

        return !out.host.empty();
    }

    class Client {
    public:
        //the second we pass this line i fully stop understanding what is going on btw
        explicit Client(std::atomic<bool>& enabled_flag)
            : enabled_(enabled_flag)
            , worker_([this](std::stop_token st) { run(st); }) {}

        ~Client() {
            stop();
        }

        Client(const Client&) = delete;
        Client& operator=(const Client&) = delete;

        void notify(std::string url, std::string msg) {
            if (!enabled_.load(std::memory_order_acquire)) {
                return;
            }
            {
                std::lock_guard lock(queue_mutex_);
                queue_.push(Notification{std::move(url), std::move(msg)});
            }
            cv_.notify_one();
        }

        void stop() {
            worker_.request_stop();
            cv_.notify_all();
            if (worker_.joinable()) {
                worker_.join();
            }
        }

    private:
        void run(std::stop_token st) {
            std::unordered_map<std::string, std::unique_ptr<httplib::SSLClient>> https_clients;
            std::unordered_map<std::string, std::unique_ptr<httplib::Client>> http_clients;

            while (true) {
                Notification item;
                {
                    std::unique_lock lock(queue_mutex_);
                    cv_.wait(lock, st, [this] { return !queue_.empty(); });
                    if (st.stop_requested() && queue_.empty()) {
                        break;
                    }
                    item = std::move(queue_.front());
                    queue_.pop();
                }

                if (!enabled_.load(std::memory_order_acquire)) {
                    continue;
                }

                ParsedUrl parsed;
                if (!parse_url(item.url, parsed)) {
                    continue;
                }

                const std::string key = parsed.host + ":" + std::to_string(parsed.port);
                httplib::Headers headers = {
                    {"Content-Type", "text/plain; charset=utf-8"}
                };

                if (parsed.is_https) {
                    auto& cli = https_clients[key];
                    if (!cli) {
                        cli = std::make_unique<httplib::SSLClient>(parsed.host, parsed.port);
                        cli->enable_server_certificate_verification(true);
                        cli->set_connection_timeout(5, 0);
                        cli->set_read_timeout(10, 0);
                        cli->set_write_timeout(10, 0);
                    }
                    cli->Post(parsed.path, headers, item.message, "text/plain; charset=utf-8");
                } else {
                    auto& cli = http_clients[key];
                    if (!cli) {
                        cli = std::make_unique<httplib::Client>(parsed.host, parsed.port);
                        cli->set_connection_timeout(5, 0);
                        cli->set_read_timeout(10, 0);
                        cli->set_write_timeout(10, 0);
                    }
                    cli->Post(parsed.path, headers, item.message, "text/plain; charset=utf-8");
                }
            }
        }

        std::atomic<bool>& enabled_;
        std::mutex queue_mutex_;
        std::condition_variable_any cv_;
        std::queue<Notification> queue_;
        std::jthread worker_;
    };

}
