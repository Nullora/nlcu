#pragma once
#include <string_view>
namespace clrs {
    inline constexpr std::string_view reset  = "\033[0m";
    inline constexpr std::string_view bold   = "\033[1m";
    inline constexpr std::string_view red    = "\033[31m";
    inline constexpr std::string_view green  = "\033[32m";
    inline constexpr std::string_view yellow = "\033[33m";
    inline constexpr std::string_view blue   = "\033[34m";
    inline constexpr std::string_view cyan   = "\033[36m";
}
