
#include "forma/action_journal.hpp"

#include <iostream>
#include <string>

int main() {
    using namespace forma;

    const Action action{
        .type = ActionType::SetHostname,
        .current_value = "pop-os",
        .desired_value = "forma-desktop"
    };

    ActionJournal journal;

    if (!journal.empty() || journal.size() != 0) {
        std::cerr << "New journal is not empty.\n";
        return 1;
    }

    journal.record(
        0,
        ActionEventType::ExecutionStarted,
        action
    );

    journal.record(
        0,
        ActionEventType::ExecutionFailed,
        action,
        "Injected failure."
    );

    journal.record(
        0,
        ActionEventType::RollbackStarted,
        action
    );

    journal.record(
        0,
        ActionEventType::RollbackSucceeded,
        action
    );

    if (journal.size() != 4) {
        std::cerr << "Unexpected journal size.\n";
        return 1;
    }

    if (journal.events[0].type !=
            ActionEventType::ExecutionStarted ||
        journal.events[1].type !=
            ActionEventType::ExecutionFailed ||
        journal.events[2].type !=
            ActionEventType::RollbackStarted ||
        journal.events[3].type !=
            ActionEventType::RollbackSucceeded) {

        std::cerr << "Incorrect journal event ordering.\n";
        return 1;
            }

    if (journal.events[1].message != "Injected failure.") {
        std::cerr << "Failure message was not preserved.\n";
        return 1;
    }

    if (journal.events[0].action_index != 0 ||
        journal.events[0].action.desired_value !=
            "forma-desktop") {

        std::cerr << "Action metadata was not preserved.\n";
        return 1;
            }

    std::cout
        << "Action journal creation verified.\n"
        << "Event ordering verified.\n"
        << "Action metadata and messages preserved.\n";

    return 0;
}
