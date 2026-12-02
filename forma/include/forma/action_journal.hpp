
#pragma once

#include "forma/action_plan.hpp"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace forma {

    enum class ActionEventType {
        ExecutionStarted,
        ExecutionSucceeded,
        ExecutionFailed,
        RollbackStarted,
        RollbackSucceeded,
        RollbackFailed
    };

    struct ActionEvent {
        std::size_t action_index = 0;

        ActionEventType type =
            ActionEventType::ExecutionStarted;

        Action action{};

        std::string message;
    };

    struct ActionJournal {
        std::vector<ActionEvent> events;

        void record(
            std::size_t action_index,
            ActionEventType type,
            const Action& action,
            std::string message = {}
        ) {
            events.push_back(ActionEvent{
                .action_index = action_index,
                .type = type,
                .action = action,
                .message = std::move(message)
            });
        }

        [[nodiscard]]
        bool empty() const noexcept {
            return events.empty();
        }

        [[nodiscard]]
        std::size_t size() const noexcept {
            return events.size();
        }
    };

} // namespace forma
