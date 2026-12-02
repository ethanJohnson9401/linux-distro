
#pragma once

#include <stdexcept>
#include <string>
#include <utility>

namespace forma {

    enum class RecoveryOutcome {
        NotAttempted,
        Succeeded,
        Failed
    };

    class RecoveryError : public std::runtime_error {
    public:
        RecoveryError(
            std::string execution_error,
            RecoveryOutcome outcome,
            std::string rollback_error = {}
        )
            : std::runtime_error(
                outcome == RecoveryOutcome::Failed
                    ? "Execution failed and rollback also failed: "
                          + rollback_error
                    : execution_error
              ),
              execution_error_(std::move(execution_error)),
              rollback_error_(std::move(rollback_error)),
              outcome_(outcome) {}

        [[nodiscard]]
        RecoveryOutcome outcome() const noexcept {
            return outcome_;
        }

        [[nodiscard]]
        const std::string& execution_error() const noexcept {
            return execution_error_;
        }

        [[nodiscard]]
        const std::string& rollback_error() const noexcept {
            return rollback_error_;
        }

    private:
        std::string execution_error_;
        std::string rollback_error_;
        RecoveryOutcome outcome_;
    };

} // namespace forma
