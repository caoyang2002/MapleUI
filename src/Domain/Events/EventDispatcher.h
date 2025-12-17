

// src/Domain/Events/EventDispatcher.h
#pragma once
#include <functional>
#include <unordered_map>
#include <vector>
#include <memory>
#include "Event.h"

namespace MapleUI::Domain::Events {

class EventDispatcher {
private:
    std::unordered_map<EventType, std::vector<std::function<void(const Event&)>>> handlers_;

public:
    void subscribe(EventType type, std::function<void(const Event&)> handler) {
        handlers_[type].push_back(handler);
    }

    void dispatch(const Event& event) {
        auto it = handlers_.find(event.getType());
        if (it != handlers_.end()) {
            for (auto& handler : it->second) {
                handler(event);
            }
        }
    }

    void clear() {
        handlers_.clear();
    }
};

} // namespace MapleUI::Domain::Events
