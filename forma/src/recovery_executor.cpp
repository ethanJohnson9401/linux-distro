
#include "forma/recovery_executor.hpp"

#include "forma/action_executor.hpp"
#include "forma/recovery_error.hpp"

#include <exception>
#include <optional>
#include <string>

namespace forma {

ExecutionReport execute_with_report(
    const ActionPlan& plan,
    SystemBackend& backend
) {
    const SystemState initial = backend.read_state();

    try {
        const ExecutionResult result =
            execute_actions_with_rollback(plan, backend);

        return ExecutionReport{
            .status = ExecutionStatus::Success,
            .initial_state = initial,
            .final_state = result.final_state,
            .actions_completed = result.actions_applied,
            .message = "All actions completed successfully.",
            .recovery_outcome = RecoveryOutcome::NotAttempted,
            .execution_error = "",
            .rollback_error = ""
        };

    } catch (const RecoveryError& error) {
        std::optional<SystemState> final_state;

        try {
            final_state = backend.read_state();
        } catch (...) {
            // Unknown: never substitute initial state.
        }

        const bool recovered =
            error.outcome() == RecoveryOutcome::Succeeded &&
            final_state.has_value() &&
            final_state->hostname == initial.hostname;

        const ExecutionStatus status = recovered
            ? ExecutionStatus::FailedRecovered
            : ExecutionStatus::FailedUnrecovered;

        std::string message = error.what();

        if (!final_state.has_value()) {
            message += " Final state could not be verified.";
        } else if (
            error.outcome() == RecoveryOutcome::Succeeded &&
            !recovered
        ) {
            message += " Final state differs from initial state.";
        }

        return ExecutionReport{
            .status = status,
            .initial_state = initial,
            .final_state = final_state,
            .actions_completed = 0,
            .message = message,
            .recovery_outcome = error.outcome(),
            .execution_error = error.execution_error(),
            .rollback_error = error.rollback_error()
        };

    } catch (const std::exception& error) {
        std::optional<SystemState> final_state;

        try {
            final_state = backend.read_state();
        } catch (...) {
            // Final state remains unknown.
        }

        std::string message = error.what();

        if (!final_state.has_value()) {
            message += " Final state could not be verified.";
        }

        return ExecutionReport{
            .status = ExecutionStatus::FailedUnrecovered,
            .initial_state = initial,
            .final_state = final_state,
            .actions_completed = 0,
            .message = message,
            .recovery_outcome = RecoveryOutcome::NotAttempted,
            .execution_error = error.what(),
            .rollback_error = ""
        };
    }
}

} // namespace forma
