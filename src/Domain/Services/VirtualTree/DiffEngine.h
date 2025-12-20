

// ============================================================================
// src/Domain/Services/VirtualTree/DiffEngine.h
// ============================================================================
#pragma once
#include "VNode.h"
#include <vector>
#include <memory>

namespace MapleUI::Domain::Services::VirtualTree {

enum class DiffType {
    Create,
    Update,
    Delete,
    Move
};

struct Diff {
    DiffType type;
    std::shared_ptr<VNode> oldNode;
    std::shared_ptr<VNode> newNode;
    size_t index = 0;
};

class DiffEngine {
public:
    static std::vector<Diff> diff(
        const std::shared_ptr<VNode>& oldNode,
        const std::shared_ptr<VNode>& newNode
    ) {
        std::vector<Diff> diffs;

        if (!oldNode && !newNode) {
            return diffs;
        }

        if (!oldNode) {
            diffs.push_back({DiffType::Create, nullptr, newNode});
            return diffs;
        }

        if (!newNode) {
            diffs.push_back({DiffType::Delete, oldNode, nullptr});
            return diffs;
        }

        if (oldNode->type != newNode->type || oldNode->key != newNode->key) {
            diffs.push_back({DiffType::Delete, oldNode, nullptr});
            diffs.push_back({DiffType::Create, nullptr, newNode});
            return diffs;
        }

        if (propsChanged(oldNode, newNode)) {
            diffs.push_back({DiffType::Update, oldNode, newNode});
        }

        diffChildren(oldNode, newNode, diffs);

        return diffs;
    }

private:
    static bool propsChanged(
        const std::shared_ptr<VNode>& oldNode,
        const std::shared_ptr<VNode>& newNode
    ) {
        if (oldNode->props.size() != newNode->props.size()) {
            return true;
        }

        for (const auto& [key, value] : newNode->props) {
            if (oldNode->props.find(key) == oldNode->props.end()) {
                return true;
            }
        }

        return false;
    }

    static void diffChildren(
        const std::shared_ptr<VNode>& oldNode,
        const std::shared_ptr<VNode>& newNode,
        std::vector<Diff>& diffs
    ) {
        size_t oldSize = oldNode->children.size();
        size_t newSize = newNode->children.size();
        size_t common = std::min(oldSize, newSize);

        for (size_t i = 0; i < common; ++i) {
            auto childDiffs = diff(oldNode->children[i], newNode->children[i]);
            diffs.insert(diffs.end(), childDiffs.begin(), childDiffs.end());
        }

        for (size_t i = common; i < newSize; ++i) {
            diffs.push_back({DiffType::Create, nullptr, newNode->children[i], i});
        }

        for (size_t i = common; i < oldSize; ++i) {
            diffs.push_back({DiffType::Delete, oldNode->children[i], nullptr, i});
        }
    }
};

} // namespace MapleUI::Domain::Services::VirtualTree
