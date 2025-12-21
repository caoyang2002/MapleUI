
// // src/Infrastructure/Repositories/WindowRepository.h
// #pragma once
// #include "../../Domain/Services/IWindowRepository.h"
// #include <unordered_map>
// #include <mutex>

// namespace MapleUI::Infrastructure::Repositories {

// class WindowRepository : public Domain::Services::IWindowRepository {
// private:
//     std::unordered_map<Domain::Entities::WindowId, std::shared_ptr<Domain::Entities::Window>> windows_;
//     mutable std::mutex mutex_;

// public:
//     void save(std::shared_ptr<Domain::Entities::Window> window) override;
//     std::optional<std::shared_ptr<Domain::Entities::Window>> findById(Domain::Entities::WindowId id) override;
//     void remove(Domain::Entities::WindowId id) override;
//     std::vector<std::shared_ptr<Domain::Entities::Window>> findAll() override;
// };

// } // namespace MapleUI::Infrastructure::Repositories
