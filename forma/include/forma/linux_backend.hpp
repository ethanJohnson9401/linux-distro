#pragma once

#include "forma/system_backend.hpp"

namespace forma {

    class LinuxSystemBackend final : public SystemBackend {
    public:
        [[nodiscard]]
        SystemState read_state() const override;

        void set_hostname(
            const std::string& hostname
        ) override;
    };

} // namespace forma