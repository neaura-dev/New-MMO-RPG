#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <charconv>
#include <cctype>
#include <cstddef>

namespace unl {
    inline std::vector<std::string_view> tokenize(std::string_view line) {
        std::vector<std::string_view> tokens;
        std::size_t start = 0;
        while (start < line.size()) {
            start = line.find_first_not_of(" \t\r\n", start);
            if (start == std::string_view::npos) {
                break;
            }
            std::size_t end = line.find_first_of(" \t\r\n", start);
            if (end == std::string_view::npos) {
             end = line.size();
            }
            tokens.push_back(line.substr(start, end - start));
            start = end;
        }
        return tokens;
    }

    inline std::optional<int> parse_int(std::string_view sv) {
        int value {};
        auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
        if (ec != std::errc{} || ptr != sv.data() + sv.size()) {
            return std::nullopt;
        }
        return value;
    }

    inline std::optional<std::size_t> parse_size_t(std::string_view sv) {
        std::size_t value{};
        auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
        if (ec != std::errc{} || ptr != sv.data() + sv.size()) {
            return std::nullopt;
        }
        return value;
    }
    
    inline std::optional<std::pair<std::size_t, std::size_t>> parse_coords(std::string_view sv) {
        auto comma = sv.find(',');
        if (comma == std::string_view::npos) return std::nullopt;
        
        auto x = parse_size_t(sv.substr(0, comma));
        auto y = parse_size_t(sv.substr(comma + 1));
        
        if (x && y) {
            return std::make_pair(*x, *y);
        }
        return std::nullopt;
    }
}