

// ============================================================================
// src/Domain/Repositories/IWindowRepository.h
// ============================================================================
#pragma once
#include <memory>
#include <vector>

namespace MapleUI::Domain::Aggregates {
    class UITreeAggregate;
}

namespace MapleUI::Domain::Entities {
    class WindowId;
}

namespace MapleUI::Domain::Repositories {

class IWindowRepository {
public:
    virtual ~IWindowRepository() = default;

    virtual void save(std::shared_ptr<Aggregates::UITreeAggregate> aggregate) = 0;
    virtual std::shared_ptr<Aggregates::UITreeAggregate> findById(Entities::WindowId id) = 0;
    virtual void remove(Entities::WindowId id) = 0;
    virtual std::vector<std::shared_ptr<Aggregates::UITreeAggregate>> findAll() = 0;
    virtual size_t count() const = 0;
};

} // namespace MapleUI::Domain::Repositories
