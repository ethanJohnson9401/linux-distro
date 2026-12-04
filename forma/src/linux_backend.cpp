#include "forma/linux_backend.hpp"

#include "forma/system_state.hpp"

#include <cerrno>
#include <stdexcept>
#include <system_error>
#include <unistd.h>

namespace forma {

    SystemState LinuxSystemBackend::read_state() const {
        return read_system_state();
    }

    void LinuxSystemBackend::set_hostname(
        const std::string& hostname
    ) {
        if (hostname.empty()) {
            throw std::invalid_argument(
                "Hostname cannot be empty."
            );
        }

        if (::sethostname(hostname.c_str(), hostname.size()) != 0) {
            throw std::system_error(
                errno,
                std::generic_category(),
                "Failed to set system hostname"
            );
        }
    }

} // namespace forma