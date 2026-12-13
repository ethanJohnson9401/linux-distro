
#include "forma/cpu_inspector.hpp"

#include <iostream>
#include <sstream>
#include <string>

int main() {
    const std::string sample = R"(
processor   : 0
vendor_id   : GenuineIntel
model name  : Test CPU 3.50GHz

processor   : 1
vendor_id   : GenuineIntel
model name  : Test CPU 3.50GHz

processor   : 2
vendor_id   : GenuineIntel
model name  : Test CPU 3.50GHz

processor   : 3
vendor_id   : GenuineIntel
model name  : Test CPU 3.50GHz
)";

    std::istringstream input(sample);

    const forma::CpuInfo info =
        forma::parse_cpu_info(input);

    if (info.model != "Test CPU 3.50GHz") {
        std::cerr << "Incorrect CPU model\n";
        return 1;
    }

    if (info.logical_processors != 4) {
        std::cerr << "Incorrect logical processor count\n";
        return 1;
    }

    std::istringstream empty_input("");
    const forma::CpuInfo empty =
        forma::parse_cpu_info(empty_input);

    if (empty.model != "Unknown processor" ||
        empty.logical_processors != 0) {
        std::cerr << "Incorrect empty-input handling\n";
        return 1;
        }

    std::cout << "CPU inspector tests passed.\n";
    return 0;
}