
#include "forma/cpu_inspector.hpp"

#include <fstream>
#include <istream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace forma {

    namespace {

        std::string trim(std::string_view text) {
            const auto begin = text.find_first_not_of(" \t\r\n");

            if (begin == std::string_view::npos) {
                return {};
            }

            const auto end = text.find_last_not_of(" \t\r\n");

            return std::string(text.substr(begin, end - begin + 1));
        }

    } // namespace

    CpuInfo parse_cpu_info(std::istream& input) {
        CpuInfo result;
        std::string line;

        while (std::getline(input, line)) {
            const auto separator = line.find(':');

            if (separator == std::string::npos) {
                continue;
            }

            const std::string_view line_view{
                line.data(),
                line.size()
            };

            const std::string key =
                trim(line_view.substr(0, separator));

            const std::string value =
                trim(line_view.substr(separator + 1));

            if (key == "model name" && result.model.empty()) {
                result.model = value;
            }

            if (key == "processor") {
                ++result.logical_processors;
            }
        }

        if (result.model.empty()) {
            result.model = "Unknown processor";
        }

        return result;
    }

    CpuInfo LinuxCpuInspector::inspect() const {
        std::ifstream file("/proc/cpuinfo");

        if (!file) {
            throw std::runtime_error(
                "Failed to open /proc/cpuinfo"
            );
        }

        const CpuInfo info = parse_cpu_info(file);

        if (info.logical_processors == 0) {
            throw std::runtime_error(
                "No logical processors found in /proc/cpuinfo"
            );
        }

        return info;
    }

} // namespace forma