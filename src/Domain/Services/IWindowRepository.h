// // src/Domain/Services/IWindowRepository.h
// #pragma once
// #include <memory>
// #include <optional>
// #include "../Entities/Window.h"
// #include "../Entities/WindowId.h"

// namespace MapleUI::Domain::Services {

// class IWindowRepository {
// public:
//     virtual ~IWindowRepository() = default;

//     virtual void save(std::shared_ptr<Entities::Window> window) = 0;
//     virtual std::optional<std::shared_ptr<Entities::Window>> findById(Entities::WindowId id) = 0;
//     virtual void remove(Entities::WindowId id) = 0;
//     virtual std::vector<std::shared_ptr<Entities::Window>> findAll() = 0;
// };

// } // namespace MapleUI::Domain::Services
