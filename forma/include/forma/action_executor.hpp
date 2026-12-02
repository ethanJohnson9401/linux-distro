
#pragma once

#include "forma/action_journal.hpp"
#include "forma/action_plan.hpp"
#include "forma/system_backend.hpp"
#include "forma/system_state.hpp"

#include <cstddef>

namespace forma {

// ============================================================
// Execution result
// ============================================================

struct ExecutionResult {
    SystemState final_state;
    std::size_t actions_applied = 0;
};

// ============================================================
// Simulation
// ============================================================

// Simulates an action plan against an in-memory copy.
// Does not modify the supplied initial state or host system.
ExecutionResult simulate_actions(
    const ActionPlan& plan,
    const SystemState& initial_state
);

// ============================================================
// Standard backend execution
// ============================================================

// Executes actions against a supplied backend.
//
// Validates the complete plan before writing, but does not
// automatically roll back actions when execution fails.
ExecutionResult execute_actions(
    const ActionPlan& plan,
    SystemBackend& backend
);

// ============================================================
// Backend execution with rollback
// ============================================================

// Executes actions with best-effort rollback.
//
// If execution fails, attempts to reverse completed actions
// and recover an in-flight action that modified state.
//
// No explicit journal is returned by this overload.
ExecutionResult execute_actions_with_rollback(
    const ActionPlan& plan,
    SystemBackend& backend
);

// ============================================================
// Journal-aware execution with rollback
// ============================================================

// Same execution and rollback behavior, but records action
// events in the supplied journal.
//
// Events remain available to the caller even if execution
// throws an exception.
//
// The journal is append-only and is not automatically cleared.
ExecutionResult execute_actions_with_rollback(
    const ActionPlan& plan,
    SystemBackend& backend,
    ActionJournal& journal
);

} // namespace forma
