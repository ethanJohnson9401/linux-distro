
#include "forma/recovery_executor.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

class UnreadableBackend final : public forma::SystemBackend {
public:
    explicit UnreadableBackend(forma::SystemState initial)
        : state_(std::move(initial)) {}

    [[nodiscard]]
    forma::SystemState read_state() const override {
        ++read_count_;

        // Allow preflight and execution reads.
        // Fail subsequent reads during rollback verification
        // and final report collection.
        if (read_count_ >= 5) {
            throw std::runtime_error(
                "Injected backend read failure."
            );
        }

        return state_;
    }

    void set_hostname(const std::string& hostname) override {
        ++write_count_;

        if (write_count_ == 2) {
            throw std::runtime_error(
                "Injected execution failure."
            );
        }

        state_.hostname = hostname;
    }

private:
    forma::SystemState state_;
    mutable int read_count_ = 0;
    int write_count_ = 0;
};

} // namespace

int main() {
    using namespace forma;

    UnreadableBackend backend(
        SystemState{.hostname = "pop-os"}
    );

    const ActionPlan plan{
        .actions = {
            {
                .type = ActionType::SetHostname,
                .current_value = "pop-os",
                .desired_value = "forma-test"
            },
            {
                .type = ActionType::SetHostname,
                .current_value = "forma-test",
                .desired_value = "forma-desktop"
            }
        }
    };

    const ExecutionReport report =
        execute_with_report(plan, backend);

    if (report.status != ExecutionStatus::FailedUnrecovered) {
        std::cerr << "Unverified recovery was not reported.\n";
        return 1;
    }

    if (report.final_state_known()) {
        std::cerr << "Unknown final state was reported as known.\n";
        return 1;
    }

    if (!report.requires_attention()) {
        std::cerr << "Recovery failure was not flagged.\n";
        return 1;
    }

    if (report.execution_error !=
        "Injected execution failure.") {
        std::cerr << "Original execution error was lost.\n";
        return 1;
    }

    if (report.rollback_error !=
        "Injected backend read failure.") {
        std::cerr << "Rollback error was lost.\n";
        return 1;
    }

    std::cout
        << "Unknown final state correctly represented.\n"
        << "Unverified recovery correctly flagged.\n"
        << "Execution and rollback errors preserved.\n";

    return 0;
}
