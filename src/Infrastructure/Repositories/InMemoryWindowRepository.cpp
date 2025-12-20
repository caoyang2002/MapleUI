

// ============================================================================
// src/Infrastructure/Repositories/InMemoryWindowRepository.cpp
// ============================================================================
#include "InMemoryWindowRepository.h"

namespace MapleUI::Infrastructure::Repositories {

void InMemoryWindowRepository::save(std::shared_ptr<Domain::Aggregates::UITreeAggregate> aggregate) {
    std::lock_guard lock(mutex_);

    if (!aggregate) {
        throw std::invalid_argument("Aggregate cannot be null");
    }

    if (!aggregate->validate()) {
        throw std::logic_error("Cannot save invalid aggregate");
    }

    aggregates_[aggregate->getId()] = aggregate;
}

std::shared_ptr<Domain::Aggregates::UITreeAggregate>
InMemoryWindowRepository::findById(Domain::Entities::WindowId id) {
    std::lock_guard lock(mutex_);

    auto it = aggregates_.find(id);
    return it != aggregates_.end() ? it->second : nullptr;
}

void InMemoryWindowRepository::remove(Domain::Entities::WindowId id) {
    std::lock_guard lock(mutex_);
    aggregates_.erase(id);
}

std::vector<std::shared_ptr<Domain::Aggregates::UITreeAggregate>>
InMemoryWindowRepository::findAll() {
    std::lock_guard lock(mutex_);

    std::vector<std::shared_ptr<Domain::Aggregates::UITreeAggregate>> result;
    result.reserve(aggregates_.size());

    for (const auto& [id, aggregate] : aggregates_) {
        result.push_back(aggregate);
    }

    return result;
}

size_t InMemoryWindowRepository::count() const {
    std::lock_guard lock(mutex_);
    return aggregates_.size();
}

} // namespace MapleUI::Infrastructure::Repositories
