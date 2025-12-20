

// // ============================================================================
// // src/Infrastructure/EventBus/EventBus.h
// // ============================================================================
// #pragma once
// #include "../../Domain/Events/DomainEvent.h"
// #include <functional>
// #include <unordered_map>
// #include <vector>
// #include <memory>
// #include <mutex>
// #include <queue>

// namespace MapleUI::Infrastructure::EventBus {

// class EventBus {
// private:
//     using EventHandler = std::function<void(std::shared_ptr<Domain::Events::DomainEvent>)>;

//     std::unordered_map<std::string, std::vector<EventHandler>> handlers_;
//     std::queue<std::shared_ptr<Domain::Events::DomainEvent>> eventQueue_;
//     mutable std::mutex mutex_;
//     bool processing_ = false;

// public:
//     static EventBus& instance() {
//         static EventBus instance;
//         return instance;
//     }

//     void subscribe(const std::string& eventType, EventHandler handler) {
//         std::lock_guard lock(mutex_);
//         handlers_[eventType].push_back(std::move(handler));
//     }

//     void publish(std::shared_ptr<Domain::Events::DomainEvent> event) {
//         std::lock_guard lock(mutex_);
//         eventQueue_.push(event);
//     }

//     void processEvents() {
//         std::lock_guard lock(mutex_);

//         if (processing_) return;
//         processing_ = true;

//         while (!eventQueue_.empty()) {
//             auto event = eventQueue_.front();
//             eventQueue_.pop();

//             auto it = handlers_.find(event->getEventType());
//             if (it != handlers_.end()) {
//                 for (auto& handler : it->second) {
//                     handler(event);
//                 }
//             }
//         }

//         processing_ = false;
//     }

//     void clear() {
//         std::lock_guard lock(mutex_);
//         handlers_.clear();
//         while (!eventQueue_.empty()) {
//             eventQueue_.pop();
//         }
//     }

// private:
//     EventBus() = default;
//     EventBus(const EventBus&) = delete;
//     EventBus& operator=(const EventBus&) = delete;
// };

// } // namespace MapleUI::Infrastructure::EventBus
