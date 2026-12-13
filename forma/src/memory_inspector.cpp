#include "forma/memory_inspector.hpp"

#include <charconv>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace forma {
    namespace {
        std::string_view trim(std::string_view value) {
            const auto first = value.find_first_not_of(" \t\r\n");
            if (first == std::string_view::npos) return {};
            return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
        }
    }

    MemoryInfo parse_memory_info(std::istream& input) {
        MemoryInfo result{};
        bool total_seen = false;
        bool available_seen = false;
        std::string line;
        while (std::getline(input, line)) {
            std::string_view text(line);
            const auto colon = text.find(':');
            if (colon == std::string_view::npos) continue;
            const auto key = trim(text.substr(0, colon));
            if (key != "MemTotal" && key != "MemAvailable") continue;
            bool& seen = key == "MemTotal" ? total_seen : available_seen;
            if (seen) throw std::runtime_error("Duplicate " + std::string(key) + " entry in /proc/meminfo");
            seen = true;
            text = trim(text.substr(colon + 1));
            const auto split = text.find_first_of(" \t\r\n");
            const auto number = text.substr(0, split);
            if (number.empty()) throw std::runtime_error("Malformed numeric value for " + std::string(key));
            std::uint64_t value = 0;
            const auto parsed = std::from_chars(number.data(), number.data() + number.size(), value);
            if (parsed.ec != std::errc{} || parsed.ptr != number.data() + number.size())
                throw std::runtime_error("Malformed numeric value for " + std::string(key));
            if (split == std::string_view::npos || trim(text.substr(split)) != "kB")
                throw std::runtime_error("Unsupported unit for " + std::string(key) + "; expected kB");
            if (key == "MemTotal") result.total_kib = value;
            else result.available_kib = value;
        }
        if (!total_seen) throw std::runtime_error("Missing MemTotal entry in /proc/meminfo");
        if (!available_seen) throw std::runtime_error("Missing MemAvailable entry in /proc/meminfo");
        if (result.total_kib == 0) throw std::runtime_error("MemTotal must be greater than zero");
        if (result.available_kib > result.total_kib) throw std::runtime_error("MemAvailable exceeds MemTotal");
        return result;
    }

    MemoryInfo LinuxMemoryInspector::inspect() const {
        std::ifstream file("/proc/meminfo");
        if (!file) throw std::runtime_error("Failed to open /proc/meminfo");
        return parse_memory_info(file);
    }
}
