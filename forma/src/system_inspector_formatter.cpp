
#include "forma/system_inspector_formatter.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>
#include <cstdint>

namespace forma {

    namespace {

        void print_field(
            std::ostream& output,
            const std::string& label,
            const std::string& value
        ) {
            output << "  "
                   << std::left
                   << std::setw(20)
                   << label
                   << value
                   << '\n';
        }

    } // namespace

    void print_system_info(
        const SystemInfo& info,
        std::ostream& output
    ) {
        output << "Forma Linux - System Inspection\n\n";

        // ========================================================
        // Operating system information
        // ========================================================

        output << "System\n";

        print_field(
            output,
            "Hostname:",
            info.hostname
        );

        print_field(
            output,
            "Operating system:",
            info.operating_system
        );

        print_field(
            output,
            "Architecture:",
            info.architecture
        );

        print_field(
            output,
            "Kernel:",
            info.kernel
        );

        // ========================================================
        // Processor information
        // ========================================================

        output << "\nProcessor\n";

        print_field(
            output,
            "Model:",
            info.cpu.model
        );

        print_field(
            output,
            "Logical processors:",
            std::to_string(info.cpu.logical_processors)
        );

        output << "\nMemory\n";
        constexpr double kib_per_gib = 1024.0 * 1024.0;
        const auto gib = [=](std::uint64_t kib) { return static_cast<double>(kib) / kib_per_gib; };
        const auto format_gib = [&](std::uint64_t kib) {
            std::ostringstream value;
            value << std::fixed << std::setprecision(2) << gib(kib) << " GiB";
            return value.str();
        };
        print_field(output, "Total RAM:", format_gib(info.memory.total_kib));
        print_field(output, "Available RAM:", format_gib(info.memory.available_kib));
        const auto used = info.memory.total_kib >= info.memory.available_kib
            ? info.memory.total_kib - info.memory.available_kib : 0;
        print_field(output, "Used RAM:", format_gib(used));

        // ========================================================
        // Forma Core information
        // ========================================================

        output << "\nForma Core\n";

        print_field(
            output,
            "Version:",
            "0.1.0"
        );

        print_field(
            output,
            "Mode:",
            "Read-only inspection"
        );
    }

} // namespace forma
