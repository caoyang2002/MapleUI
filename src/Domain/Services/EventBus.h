// ============================================================================
//  src/Domain/Services/EventBus.h
// ============================================================================
#pragma once
#include "../Events/WidgetEvents.h"
#include <functional>
#include <memory>
#include <vector>
#include <mutex>
#include <typeindex>
#include <unordered_map>

namespace MapleUI::Domain::Services {

class EventBus {
private:
    struct IHandler {
        virtual ~IHandler() = default;
        virtual void handle(const Events::DomainEvent& event) = 0;
    };

    template<typename TEvent>
    struct Handler : IHandler {
        std::function<void(const TEvent&)> callback;

        explicit Handler(std::function<void(const TEvent&)> cb)
            : callback(std::move(cb)) {}

        void handle(const Events::DomainEvent& event) override {
            callback(static_cast<const TEvent&>(event));
        }
    };

    std::unordered_map<
        std::type_index,
        std::vector<std::shared_ptr<IHandler>>
    > handlers_;

    mutable std::mutex mutex_;

public:
    // 订阅事件
    template<typename TEvent>
    void subscribe(std::function<void(const TEvent&)> handler) {
        std::lock_guard lock(mutex_);
        auto& vec = handlers_[typeid(TEvent)];
        vec.push_back(std::make_shared<Handler<TEvent>>(std::move(handler)));
    }

    // 发布事件
    template<typename TEvent>
    void publish(const TEvent& event) {
        std::vector<std::shared_ptr<IHandler>> localHandlers;

        {
            std::lock_guard lock(mutex_);
            auto it = handlers_.find(typeid(TEvent));
            if (it != handlers_.end()) {
                localHandlers = it->second;
            }
        }

        // 在锁外调用处理器，避免死锁
        for (auto& handler : localHandlers) {
            handler->handle(event);
        }
    }
};

} // namespace MapleUI::Domain::Services
