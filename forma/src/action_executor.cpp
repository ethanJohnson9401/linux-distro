
#include "forma/action_executor.hpp"
#include "forma/recovery_error.hpp"

#include <exception>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace forma {

// ============================================================
// Simulated execution
// ============================================================

ExecutionResult simulate_actions(
    const ActionPlan& plan,
    const SystemState& initial_state
) {
    if (plan.has_unsupported_settings()) {
        throw std::invalid_argument(
            "Cannot simulate a plan containing "
            "unsupported requested settings."
        );
    }

    ExecutionResult result{
        .final_state = initial_state,
        .actions_applied = 0
    };

    for (const Action& action : plan.actions) {
        switch (action.type) {
            case ActionType::SetHostname: {
                if (result.final_state.hostname !=
                    action.current_value) {
                    throw std::runtime_error(
                        "Simulated state does not match "
                        "the action's expected hostname."
                    );
                }

                if (action.desired_value.empty()) {
                    throw std::invalid_argument(
                        "Desired hostname cannot be empty."
                    );
                }

                result.final_state.hostname =
                    action.desired_value;

                ++result.actions_applied;
                break;
            }

            default:
                throw std::invalid_argument(
                    "Unsupported action type."
                );
        }
    }

    return result;
}

// ============================================================
// Standard backend execution
// ============================================================

ExecutionResult execute_actions(
    const ActionPlan& plan,
    SystemBackend& backend
) {
    if (plan.has_unsupported_settings()) {
        throw std::invalid_argument(
            "Cannot execute a plan containing "
            "unsupported requested settings."
        );
    }

    const SystemState initial_state =
        backend.read_state();

    // Validate the entire plan before writing anything.
    (void)simulate_actions(plan, initial_state);

    std::size_t actions_applied = 0;

    for (const Action& action : plan.actions) {
        switch (action.type) {
            case ActionType::SetHostname: {
                const SystemState current =
                    backend.read_state();

                if (current.hostname !=
                    action.current_value) {
                    throw std::runtime_error(
                        "Backend state does not match "
                        "the action's expected hostname."
                    );
                }

                if (action.desired_value.empty()) {
                    throw std::invalid_argument(
                        "Desired hostname cannot be empty."
                    );
                }

                backend.set_hostname(
                    action.desired_value
                );

                ++actions_applied;
                break;
            }

            default:
                throw std::invalid_argument(
                    "Unsupported action type."
                );
        }
    }

    return ExecutionResult{
        .final_state = backend.read_state(),
        .actions_applied = actions_applied
    };
}

// ============================================================
// Journal-aware backend execution with rollback
// ============================================================

ExecutionResult execute_actions_with_rollback(
    const ActionPlan& plan,
    SystemBackend& backend,
    ActionJournal& journal
) {
    if (plan.has_unsupported_settings()) {
        throw std::invalid_argument(
            "Cannot execute a plan containing "
            "unsupported requested settings."
        );
    }

    // --------------------------------------------------------
    // Phase 1: Preflight validation
    // --------------------------------------------------------

    const SystemState initial_state =
        backend.read_state();

    (void)simulate_actions(plan, initial_state);

    // Preserve the original action indices for journaling.
    struct IndexedAction {
        std::size_t index;
        Action action;
    };

    std::vector<IndexedAction> completed;
    completed.reserve(plan.actions.size());

    // Track a backend write that may have modified state
    // before reporting a failure.
    std::optional<IndexedAction> in_flight;

    // --------------------------------------------------------
    // Helper: Reverse and verify one action
    // --------------------------------------------------------

    const auto reverse_action =
        [&](const IndexedAction& entry) {

        const Action& action = entry.action;

        journal.record(
            entry.index,
            ActionEventType::RollbackStarted,
            action
        );

        try {
            const SystemState current =
                backend.read_state();

            if (current.hostname !=
                action.desired_value) {
                throw std::runtime_error(
                    "Cannot safely roll back: "
                    "backend state has changed."
                );
            }

            // Attempt to restore the value that existed
            // before this action.
            backend.set_hostname(
                action.current_value
            );

            // A successful write return is not enough;
            // verify the observed state afterward.
            const SystemState restored =
                backend.read_state();

            if (restored.hostname !=
                action.current_value) {
                throw std::runtime_error(
                    "Rollback verification failed."
                );
            }

            journal.record(
                entry.index,
                ActionEventType::RollbackSucceeded,
                action
            );

        } catch (const std::exception& error) {
            journal.record(
                entry.index,
                ActionEventType::RollbackFailed,
                action,
                error.what()
            );

            throw;

        } catch (...) {
            journal.record(
                entry.index,
                ActionEventType::RollbackFailed,
                action,
                "Unknown rollback failure."
            );

            throw;
        }
    };

    try {
        // ----------------------------------------------------
        // Phase 2: Execute actions and record events
        // ----------------------------------------------------

        for (std::size_t index = 0;
             index < plan.actions.size();
             ++index) {

            const Action& action =
                plan.actions[index];

            switch (action.type) {
                case ActionType::SetHostname: {
                    const SystemState current =
                        backend.read_state();

                    if (current.hostname !=
                        action.current_value) {
                        throw std::runtime_error(
                            "Backend state changed "
                            "during execution."
                        );
                    }

                    // Record the in-flight action before
                    // invoking the backend.
                    in_flight = IndexedAction{
                        .index = index,
                        .action = action
                    };

                    journal.record(
                        index,
                        ActionEventType::ExecutionStarted,
                        action
                    );

                    try {
                        backend.set_hostname(
                            action.desired_value
                        );

                    } catch (const std::exception& error) {
                        journal.record(
                            index,
                            ActionEventType::ExecutionFailed,
                            action,
                            error.what()
                        );

                        throw;

                    } catch (...) {
                        journal.record(
                            index,
                            ActionEventType::ExecutionFailed,
                            action,
                            "Unknown execution failure."
                        );

                        throw;
                    }

                    completed.push_back(
                        IndexedAction{
                            .index = index,
                            .action = action
                        }
                    );

                    in_flight.reset();

                    journal.record(
                        index,
                        ActionEventType::ExecutionSucceeded,
                        action
                    );

                    break;
                }

                default:
                    throw std::invalid_argument(
                        "Unsupported action type."
                    );
            }
        }

        // ----------------------------------------------------
        // Phase 3: Successful execution
        // ----------------------------------------------------

        return ExecutionResult{
            .final_state = backend.read_state(),
            .actions_applied = completed.size()
        };

    } catch (...) {
        // ----------------------------------------------------
        // Phase 4: Preserve the original failure
        // ----------------------------------------------------

        const std::exception_ptr original_error =
            std::current_exception();

        std::string execution_message =
            "Unknown execution failure.";

        try {
            std::rethrow_exception(original_error);

        } catch (const std::exception& error) {
            execution_message = error.what();

        } catch (...) {
            // Non-standard execution exception.
        }

        bool recovery_performed = false;

        try {
            // ------------------------------------------------
            // Phase 5: Inspect the in-flight action
            // ------------------------------------------------

            if (in_flight.has_value()) {
                const IndexedAction& entry =
                    *in_flight;

                SystemState observed;

                try {
                    observed = backend.read_state();

                } catch (const std::exception& error) {
                    journal.record(
                        entry.index,
                        ActionEventType::RollbackFailed,
                        entry.action,
                        error.what()
                    );

                    throw;

                } catch (...) {
                    journal.record(
                        entry.index,
                        ActionEventType::RollbackFailed,
                        entry.action,
                        "In-flight state could not be read."
                    );

                    throw;
                }

                if (observed.hostname ==
                    entry.action.desired_value) {

                    // The backend applied the write before
                    // throwing. Attempt compensation.
                    reverse_action(entry);

                    recovery_performed = true;

                } else if (observed.hostname ==
                           entry.action.current_value) {

                    // This action has no observable hostname
                    // change, so no compensating write is
                    // needed for this action.

                } else {
                    const std::string message =
                        "In-flight operation left "
                        "an unexpected backend state.";

                    journal.record(
                        entry.index,
                        ActionEventType::RollbackFailed,
                        entry.action,
                        message
                    );

                    throw std::runtime_error(message);
                }
            }

            // ------------------------------------------------
            // Phase 6: Reverse previously completed actions
            // ------------------------------------------------

            for (auto it = completed.rbegin();
                 it != completed.rend();
                 ++it) {

                reverse_action(*it);

                recovery_performed = true;
            }

            // ------------------------------------------------
            // Phase 7: Verify the original state
            // ------------------------------------------------

            const SystemState restored =
                backend.read_state();

            if (restored.hostname !=
                initial_state.hostname) {
                throw std::runtime_error(
                    "Rollback verification failed: "
                    "initial hostname was not restored."
                );
            }

        } catch (const std::exception& error) {
            throw RecoveryError(
                execution_message,
                RecoveryOutcome::Failed,
                error.what()
            );

        } catch (...) {
            throw RecoveryError(
                execution_message,
                RecoveryOutcome::Failed,
                "Unknown rollback failure."
            );
        }

        // ----------------------------------------------------
        // Phase 8: Report the recovery outcome
        // ----------------------------------------------------

        throw RecoveryError(
            execution_message,
            recovery_performed
                ? RecoveryOutcome::Succeeded
                : RecoveryOutcome::NotAttempted
        );
    }
}

// ============================================================
// Compatibility overload
// ============================================================

ExecutionResult execute_actions_with_rollback(
    const ActionPlan& plan,
    SystemBackend& backend
) {
    // Older callers do not require the event history.
    ActionJournal journal;

    return execute_actions_with_rollback(
        plan,
        backend,
        journal
    );
}

} // namespace forma
