#include "forma/memory_inspector.hpp"
#include "forma/system_inspector_formatter.hpp"

#include <iostream>
#include <array>
#include <sstream>
#include <stdexcept>
#include <string>

int main() {
    using namespace forma;
    std::istringstream input("MemTotal:  16777216 kB\nMemFree: 100 kB\nMemAvailable:\t10485760 kB\n");
    const auto info = parse_memory_info(input);
    if (info.total_kib != 16777216 || info.available_kib != 10485760) return 1;
    const auto rejects = [](const std::string& sample) {
        std::istringstream stream(sample);
        try { (void) parse_memory_info(stream); } catch (const std::runtime_error&) { return true; }
        return false;
    };
    const std::string valid = "MemTotal: 10 kB\nMemAvailable: 5 kB\n";
    const std::array<std::string, 8> invalid_samples{std::string{}, "MemAvailable: 1 kB\n", "MemTotal: 1 kB\n",
         "MemTotal: 1 kB\nMemTotal: 1 kB\nMemAvailable: 1 kB\n",
         "MemTotal: x kB\nMemAvailable: 1 kB\n", "MemTotal: 1 MB\nMemAvailable: 1 kB\n",
         "MemTotal: 0 kB\nMemAvailable: 0 kB\n", "MemTotal: 1 kB\nMemAvailable: 2 kB\n"};
    for (const auto& sample : invalid_samples) {
        if (!rejects(sample)) { std::cerr << "Parser accepted invalid input\n"; return 1; }
    }
    std::istringstream valid_stream(valid);
    const SystemInfo system{.memory = parse_memory_info(valid_stream)};
    std::ostringstream output;
    print_system_info(system, output);
    const auto rendered = output.str();
    if (rendered.find("Total RAM:") == std::string::npos || rendered.find("0.00 GiB") == std::string::npos || rendered.find("Used RAM:") == std::string::npos) return 1;
    const auto a = rendered.find("\nSystem\n"), b = rendered.find("\nProcessor\n"), c = rendered.find("\nMemory\n"), d = rendered.find("\nForma Core\n");
    if (!(a < b && b < c && c < d)) return 1;
    std::cout << "Memory inspector tests passed.\n";
}
