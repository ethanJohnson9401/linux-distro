
#pragma once

#include "forma/recovery_error.hpp"
#include "forma/system_state.hpp"

#include <cstddef>
#include <optional>
#include <string>

namespace forma {

    enum class ExecutionStatus {
        Success,
        FailedRecovered,
        FailedUnrecovered
    };

    struct ExecutionReport {
        ExecutionStatus status;

        SystemState initial_state;

        // Empty when the final state cannot be read.
        std::optional<SystemState> final_state;

        std::size_t actions_completed = 0;

        std::string message;

        // Explicit information about recovery.
        RecoveryOutcome recovery_outcome =
            RecoveryOutcome::NotAttempted;

        // Preserve both errors independently.
        std::string execution_error;
        std::string rollback_error;

        [[nodiscard]]
        bool succeeded() const noexcept {
            return status == ExecutionStatus::Success;
        }

        [[nodiscard]]
        bool requires_attention() const noexcept {
            return status == ExecutionStatus::FailedUnrecovered;
        }

        [[nodiscard]]
        bool final_state_known() const noexcept {
            return final_state.has_value();
        }
    };

} // namespace forma
