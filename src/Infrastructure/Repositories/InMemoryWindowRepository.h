// ============================================================================
// src/Infrastructure/Repositories/InMemoryWindowRepository.h
// ============================================================================
#pragma once
#include "../../Domain/Repositories/IWindowRepository.h"
#include "../../Domain/Aggregates/UITreeAggregate.h"
#include "../../Domain/Entities/WindowId.h"
#include <unordered_map>
#include <mutex>

namespace MapleUI::Infrastructure::Repositories {

class InMemoryWindowRepository : public Domain::Repositories::IWindowRepository {
private:
    std::unordered_map<
        Domain::Entities::WindowId,
        std::shared_ptr<Domain::Aggregates::UITreeAggregate>
    > aggregates_;

    mutable std::mutex mutex_;

public:
    void save(std::shared_ptr<Domain::Aggregates::UITreeAggregate> aggregate) override;
    std::shared_ptr<Domain::Aggregates::UITreeAggregate> findById(Domain::Entities::WindowId id) override;
    void remove(Domain::Entities::WindowId id) override;
    std::vector<std::shared_ptr<Domain::Aggregates::UITreeAggregate>> findAll() override;
    size_t count() const override;
};

} // namespace MapleUI::Infrastructure::Repositories
