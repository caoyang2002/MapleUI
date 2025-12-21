

// // ============================================================================
// // src/Domain/Events/EventDispatcher.h
// // ============================================================================
// #pragma once
// #include "DomainEvent.h"
// #include <functional>
// #include <unordered_map>
// #include <vector>
// #include <memory>
// #include <mutex>

// namespace MapleUI::Domain::Events {

// class EventDispatcher {
// private:
//     using EventHandler = std::function<void(const DomainEvent&)>;
//     std::unordered_map<std::string, std::vector<EventHandler>> handlers_;
//     mutable std::mutex mutex_;

// public:
//     void subscribe(const std::string& eventType, EventHandler handler) {
//         std::lock_guard lock(mutex_);
//         handlers_[eventType].push_back(std::move(handler));
//     }

//     void dispatch(const DomainEvent& event) {
//         std::lock_guard lock(mutex_);

//         auto it = handlers_.find(event.getEventType());
//         if (it != handlers_.end()) {
//             for (auto& handler : it->second) {
//                 handler(event);
//             }
//         }
//     }

//     void clear() {
//         std::lock_guard lock(mutex_);
//         handlers_.clear();
//     }

//     void clearEventType(const std::string& eventType) {
//         std::lock_guard lock(mutex_);
//         handlers_.erase(eventType);
//     }
// };

// } // namespace MapleUI::Domain::Events
