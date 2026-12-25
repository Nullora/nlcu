#pragma once
#include "http/httplib.h"

#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "nlohmann/json.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;

struct LockfileInfo {
    int port = 0;
    std::string password;
    std::string protocol;
    bool operator==(const LockfileInfo&) const = default;
};
enum class STATE{
    LOBBY,
    MATCHMAKING,
    READY,
    INGAME,
    CHAMPSELECT,
    UNK
};

namespace lcu{
    //parse lockfile string
    inline std::vector<std::string_view> split_colon(std::string_view sv) {
        std::vector<std::string_view> parts;
        size_t start = 0;

        while (true) {
            size_t pos = sv.find(':', start);
            if (pos == std::string_view::npos) {
                parts.push_back(sv.substr(start));
                break;
            }
            parts.push_back(sv.substr(start, pos - start));
            start = pos + 1;
        }

        return parts;
    }
    //return struct
    inline std::optional<LockfileInfo> read_lockfile(const fs::path& path) {
        std::error_code ec;
        if (!fs::exists(path, ec)) {
            return std::nullopt;
        }

        std::ifstream in(path);
        if (!in) {
            return std::nullopt;
        }

        std::string line;
        if (!std::getline(in, line)) {
            return std::nullopt;
        }

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // name:pid:port:password:protocol
        auto parts = split_colon(line);
        if (parts.size() < 5) {
            return std::nullopt;
        }

        int port = 0;
        try {
            port = std::stoi(std::string(parts[2]));
        } catch (...) {
            return std::nullopt;
        }

        if (port <= 0 || port > 65535) {
            return std::nullopt;
        }

        return LockfileInfo{
            .port = port,
            .password = std::string(parts[3]),
            .protocol = std::string(parts[4]),
        };
    }

    inline httplib::Headers make_auth_headers(const LockfileInfo& info) {
        // riot: {password}
        std::string token = httplib::detail::base64_encode("riot:" + info.password);
        return {
            {"Authorization", "Basic " + token}
        };
    }

    inline std::optional<std::string> get_gameflow_phase(httplib::SSLClient& cli, const LockfileInfo& info) {
        auto res = cli.Get("/lol-gameflow/v1/gameflow-phase", make_auth_headers(info));
        if (!res || res->status < 200 || res->status >= 300) {
            return std::nullopt;
        }

        try {
            auto parsed = json::parse(res->body);
            if (parsed.is_string()) {
                return parsed.get<std::string>();
            }
        } catch (const json::parse_error&) {
            return std::nullopt;
        }

        return std::nullopt;
    }

    inline bool accept_match(httplib::SSLClient& cli, const LockfileInfo& info) {
        auto res = cli.Post("/lol-matchmaking/v1/ready-check/accept", make_auth_headers(info), "", "application/json");
        return res && res->status >= 200 && res->status < 300;
    }
    inline void adjust_flags(const std::vector<STATE>& flags, std::unordered_map<STATE, bool>& bools) {
        for (auto& [state, active] : bools) active = false;
        for (STATE state : flags) if (state != STATE::UNK) bools[state] = true;
    }


}
