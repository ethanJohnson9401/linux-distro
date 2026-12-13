
#include "forma/system_inspector_formatter.hpp"

#include <iostream>
#include <sstream>
#include <string>

int main() {
    using namespace forma;

    // Controlled test data. No system access required.
    const SystemInfo info{
        .hostname = "forma-test",
        .operating_system = "Forma Linux",
        .architecture = "x86_64",
        .kernel = "Linux 6.0.0-test",
        .cpu = CpuInfo{
            .model = "Test CPU 3.50GHz",
            .logical_processors = 4
        }
    };

    std::ostringstream output;

    print_system_info(info, output);

    const std::string result = output.str();

    const std::string expected_values[] = {
        "Forma Linux - System Inspection",
        "System",
        "Hostname:",
        "forma-test",
        "Operating system:",
        "Forma Linux",
        "Architecture:",
        "x86_64",
        "Kernel:",
        "Linux 6.0.0-test",
        "Processor",
        "Model:",
        "Test CPU 3.50GHz",
        "Logical processors:",
        "Forma Core",
        "0.1.0",
        "Read-only inspection"
    };

    // Verify that all required sections and fields exist.
    for (const std::string& value : expected_values) {
        if (result.find(value) == std::string::npos) {
            std::cerr
                << "Missing expected output: "
                << value
                << '\n';

            return 1;
        }
    }

    // Verify the exact logical processor count.
    const auto cpu_count_position =
        result.find("Logical processors:");

    if (cpu_count_position == std::string::npos) {
        std::cerr << "Missing CPU count field.\n";
        return 1;
    }

    const auto cpu_count_end =
        result.find('\n', cpu_count_position);

    const std::string cpu_count_line =
        result.substr(
            cpu_count_position,
            cpu_count_end - cpu_count_position
        );

    if (cpu_count_line.find("4") == std::string::npos) {
        std::cerr << "Incorrect logical processor count.\n";
        return 1;
    }

    // Verify section ordering.
    const auto system_position =
        result.find("\nSystem\n");

    const auto processor_position =
        result.find("\nProcessor\n");

    const auto forma_position =
        result.find("\nForma Core\n");

    if (system_position == std::string::npos ||
        processor_position == std::string::npos ||
        forma_position == std::string::npos ||
        !(system_position < processor_position &&
          processor_position < forma_position)) {
        std::cerr << "Incorrect section ordering.\n";
        return 1;
    }

    std::cout
        << "System inspection formatter verified.\n"
        << "CPU information displayed correctly.\n"
        << "Formatter test passed.\n";

    return 0;
}
