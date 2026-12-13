#pragma once

#include <cstdint>
#include <iosfwd>

namespace forma {

    struct MemoryInfo {
        std::uint64_t total_kib = 0;
        std::uint64_t available_kib = 0;
    };

    [[nodiscard]] MemoryInfo parse_memory_info(std::istream& input);

    class LinuxMemoryInspector {
    public:
        [[nodiscard]] MemoryInfo inspect() const;
    };

} // namespace forma
