
#include "forma/recovery_executor.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

// ============================================================
// Backend that modifies state before throwing an exception
// ============================================================

class PartialWriteBackend final
    : public forma::SystemBackend {
public:
    PartialWriteBackend(
        forma::SystemState initial,
        int fail_on_write
    )
        : state_(std::move(initial)),
          fail_on_write_(fail_on_write) {}

    [[nodiscard]]
    forma::SystemState read_state() const override {
        return state_;
    }

    void set_hostname(
        const std::string& hostname
    ) override {
        ++write_count_;

        // Apply the requested change before throwing.
        // This simulates a backend operation that partially
        // succeeds but reports an error afterward.
        state_.hostname = hostname;

        if (write_count_ == fail_on_write_) {
            throw std::runtime_error(
                "Injected post-write failure."
            );
        }
    }

    [[nodiscard]]
    int write_count() const noexcept {
        return write_count_;
    }

private:
    forma::SystemState state_;
    int fail_on_write_;
    int write_count_ = 0;
};

// ============================================================
// Construct a two-action hostname plan
// ============================================================

forma::ActionPlan make_plan() {
    return forma::ActionPlan{
        .actions = {
            {
                .type = forma::ActionType::SetHostname,
                .current_value = "pop-os",
                .desired_value = "forma-test"
            },
            {
                .type = forma::ActionType::SetHostname,
                .current_value = "forma-test",
                .desired_value = "forma-desktop"
            }
        }
    };
}

} // namespace

// ============================================================
// Partial-write recovery regression tests
// ============================================================

int main() {
    using namespace forma;

    const ActionPlan plan = make_plan();

    // --------------------------------------------------------
    // Test 1: First write modifies state, then throws
    // --------------------------------------------------------

    {
        PartialWriteBackend backend(
            SystemState{.hostname = "pop-os"},
            1
        );

        const ExecutionReport report =
            execute_with_report(plan, backend);

        if (report.status !=
                ExecutionStatus::FailedRecovered ||
            report.requires_attention() ||
            !report.final_state_known() ||
            report.final_state->hostname != "pop-os" ||
            report.recovery_outcome !=
                RecoveryOutcome::Succeeded ||
            report.execution_error !=
                "Injected post-write failure.") {

            std::cerr
                << "First-write recovery was "
                << "not reported correctly.\n";

            return 1;
        }

        std::cout
            << "First-write partial failure recovered.\n";
    }

    // --------------------------------------------------------
    // Test 2: Second write modifies state, then throws
    // --------------------------------------------------------

    {
        PartialWriteBackend backend(
            SystemState{.hostname = "pop-os"},
            2
        );

        const ExecutionReport report =
            execute_with_report(plan, backend);

        if (report.status !=
                ExecutionStatus::FailedRecovered ||
            report.requires_attention() ||
            !report.final_state_known() ||
            report.final_state->hostname != "pop-os" ||
            report.recovery_outcome !=
                RecoveryOutcome::Succeeded ||
            report.execution_error !=
                "Injected post-write failure.") {

            std::cerr
                << "Second-write recovery was "
                << "not reported correctly.\n";

            return 1;
        }

        std::cout
            << "Second-write partial failure recovered.\n"
            << "Original backend state restored.\n"
            << "Partial-write recovery tests passed.\n";
    }

    return 0;
}
