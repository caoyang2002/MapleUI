

// // src/Infrastructure/Repositories/WindowRepository.cpp
// #include "WindowRepository.h"

// namespace MapleUI::Infrastructure::Repositories {

// void WindowRepository::save(std::shared_ptr<Domain::Entities::Window> window) {
//     std::lock_guard<std::mutex> lock(mutex_);
//     windows_[window->getId()] = window;
// }

// std::optional<std::shared_ptr<Domain::Entities::Window>>
// WindowRepository::findById(Domain::Entities::WindowId id) {
//     std::lock_guard<std::mutex> lock(mutex_);
//     auto it = windows_.find(id);
//     if (it != windows_.end()) {
//         return it->second;
//     }
//     return std::nullopt;
// }

// void WindowRepository::remove(Domain::Entities::WindowId id) {
//     std::lock_guard<std::mutex> lock(mutex_);
//     windows_.erase(id);
// }

// std::vector<std::shared_ptr<Domain::Entities::Window>>
// WindowRepository::findAll() {
//     std::lock_guard<std::mutex> lock(mutex_);
//     std::vector<std::shared_ptr<Domain::Entities::Window>> result;
//     for (auto& pair : windows_) {
//         result.push_back(pair.second);
//     }
//     return result;
// }

// } // namespace MapleUI::Infrastructure::Repositories
