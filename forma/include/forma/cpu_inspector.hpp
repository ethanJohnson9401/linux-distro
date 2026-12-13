
#pragma once

#include <iosfwd>
#include <string>

namespace forma {

    struct CpuInfo {
        std::string model;
        unsigned int logical_processors = 0;
    };

    // Parse Linux /proc/cpuinfo from any input stream.
    // Separating parsing makes it easy to unit test.
    [[nodiscard]]
    CpuInfo parse_cpu_info(std::istream& input);

    class LinuxCpuInspector {
    public:
        [[nodiscard]]
        CpuInfo inspect() const;
    };

} // namespace forma