
#include "forma/recovery_executor.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

class CompensationFailingBackend final
    : public forma::SystemBackend {
public:
    CompensationFailingBackend(
        forma::SystemState initial,
        int execution_failure_write,
        int compensation_failure_write
    )
        : state_(std::move(initial)),
          execution_failure_write_(execution_failure_write),
          compensation_failure_write_(compensation_failure_write) {}

    [[nodiscard]]
    forma::SystemState read_state() const override {
        return state_;
    }

    void set_hostname(const std::string& hostname) override {
        ++write_count_;

        // Every write modifies the simulated state first.
        state_.hostname = hostname;

        if (write_count_ == execution_failure_write_) {
            throw std::runtime_error(
                "Injected execution failure."
            );
        }

        if (write_count_ == compensation_failure_write_) {
            throw std::runtime_error(
                "Injected compensation failure."
            );
        }
    }

private:
    forma::SystemState state_;
    int execution_failure_write_;
    int compensation_failure_write_;
    int write_count_ = 0;
};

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

bool verify_failure(
    const forma::ExecutionReport& report,
    const std::string& expected_hostname
) {
    using namespace forma;

    return
        report.status == ExecutionStatus::FailedUnrecovered &&
        report.requires_attention() &&
        !report.succeeded() &&
        report.recovery_outcome == RecoveryOutcome::Failed &&
        report.final_state_known() &&
        report.final_state->hostname == expected_hostname &&
        report.execution_error == "Injected execution failure." &&
        report.rollback_error == "Injected compensation failure.";
}

} // namespace

int main() {
    using namespace forma;

    const ActionPlan plan = make_plan();

    // Test 1:
    // Write 1 changes pop-os -> forma-test, then throws.
    // Write 2 restores forma-test -> pop-os, then throws.
    {
        CompensationFailingBackend backend(
            SystemState{.hostname = "pop-os"},
            1,
            2
        );

        const ExecutionReport report =
            execute_with_report(plan, backend);

        if (!verify_failure(report, "pop-os")) {
            std::cerr
                << "Unconfirmed compensation was "
                << "incorrectly classified.\n";
            return 1;
        }

        std::cout
            << "Unconfirmed compensation correctly flagged.\n";
    }

    // Test 2:
    // Write 1 changes pop-os -> forma-test.
    // Write 2 changes forma-test -> forma-desktop,
    // then throws.
    // Write 3 restores forma-desktop -> forma-test,
    // then throws before earlier actions are reversed.
    {
        CompensationFailingBackend backend(
            SystemState{.hostname = "pop-os"},
            2,
            3
        );

        const ExecutionReport report =
            execute_with_report(plan, backend);

        if (!verify_failure(report, "forma-test")) {
            std::cerr
                << "Incomplete compensation was "
                << "incorrectly classified.\n";
            return 1;
        }

        std::cout
            << "Incomplete compensation correctly flagged.\n"
            << "Both execution and recovery errors preserved.\n"
            << "Compensation failure tests passed.\n";
    }

    return 0;
}
