#include "forma/linux_backend.hpp"
#include "forma/system_state.hpp"

#include <iostream>
#include <stdexcept>

int main() {
    forma::LinuxSystemBackend backend;

    const forma::SystemState expected =
        forma::read_system_state();

    const forma::SystemState actual =
        backend.read_state();

    if (actual.hostname != expected.hostname) {
        std::cerr << "Linux backend returned the wrong hostname.\n";
        return 1;
    }

    try {
        backend.set_hostname("");
        std::cerr << "Empty hostname was accepted.\n";
        return 1;
    } catch (const std::invalid_argument&) {
        // Expected.
    }

    std::cout << "Linux backend tests passed.\n";
    return 0;
}