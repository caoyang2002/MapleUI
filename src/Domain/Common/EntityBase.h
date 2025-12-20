// ============================================================================
// 修复 1: src/Domain/Common/EntityBase.h - 添加 pullDomainEvents 并允许访问 id_
// ============================================================================
#pragma once
#include <cstdint>
#include <vector>
#include <memory>
#include "../Events/WidgetEvents.h"

namespace MapleUI::Domain::Common {

template<typename TId>
class EntityBase {
private:
    TId id_;
    uint32_t version_;
    std::vector<std::shared_ptr<Events::DomainEvent>> domainEvents_;

protected:
    EntityBase(TId id) : id_(id), version_(1) {}

    void incrementVersion() {
        version_++;
    }

    void addDomainEvent(std::shared_ptr<Events::DomainEvent> event) {
        domainEvents_.push_back(std::move(event));
    }

    // 🔧 新增：允许子类访问 id_
    TId getEntityId() const { return id_; }

public:
    virtual ~EntityBase() = default;

    TId getId() const { return id_; }
    uint32_t getVersion() const { return version_; }

    const std::vector<std::shared_ptr<Events::DomainEvent>>& getDomainEvents() const {
        return domainEvents_;
    }

    // 🔧 新增：提取并清空领域事件
    std::vector<std::shared_ptr<Events::DomainEvent>> pullDomainEvents() {
        auto events = std::move(domainEvents_);
        domainEvents_.clear();
        return events;
    }

    void clearDomainEvents() {
        domainEvents_.clear();
    }

    virtual bool validate() const = 0;

    bool operator==(const EntityBase& other) const {
        return id_ == other.id_;
    }

    bool operator!=(const EntityBase& other) const {
        return !(*this == other);
    }
};

} // namespace MapleUI::Domain::Common
