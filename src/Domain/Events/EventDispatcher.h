

// ============================================================================
// src/Domain/Events/EventDispatcher.h
// ============================================================================
#pragma once
#include "WindowEvent.h"
#include <functional>
#include <vector>
#include <memory>
#include <algorithm>

namespace UILib::Domain::Events {

template<typename Event>
using EventHandler = std::function<void(const Event&)>;

class EventDispatcher {
private:
    struct HandlerBase {
        virtual ~HandlerBase() = default;
        virtual void dispatch(const WindowEvent& event) = 0;
    };

    template<typename Event>
    struct TypedHandler : HandlerBase {
        EventHandler<Event> handler;

        explicit TypedHandler(EventHandler<Event> h) : handler(std::move(h)) {}

        void dispatch(const WindowEvent& event) override {
            if (auto* typed_event = std::get_if<Event>(&event)) {
                handler(*typed_event);
            }
        }
    };

    std::vector<std::unique_ptr<HandlerBase>> handlers_;

public:
    template<typename Event>
    void subscribe(EventHandler<Event> handler) {
        handlers_.push_back(
            std::make_unique<TypedHandler<Event>>(std::move(handler))
        );
    }

    void dispatch(const WindowEvent& event) {
        for (auto& handler : handlers_) {
            handler->dispatch(event);
        }
    }

    void clear() {
        handlers_.clear();
    }
};

} // namespace UILib::Domain::Events
