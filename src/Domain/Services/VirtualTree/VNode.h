

// ============================================================================
// src/Domain/Services/VirtualTree/VNode.h
// ============================================================================
#pragma once
#include <string>
#include <vector>
#include <memory>
#include <any>
#include <unordered_map>
#include <optional>

namespace MapleUI::Domain::Services::VirtualTree {

enum class VNodeType {
    Window,
    Button,
    Label,
    TextInput,
    Column,
    Row,
    Stack,
    Spacer,
    Custom
};

class VNode {
public:
    VNodeType type;
    std::string key;
    std::unordered_map<std::string, std::any> props;
    std::vector<std::shared_ptr<VNode>> children;
    void* nativeHandle = nullptr;

    VNode(VNodeType t, std::string k = "")
        : type(t), key(std::move(k)) {}

    template<typename T>
    void setProp(const std::string& name, T value) {
        props[name] = std::move(value);
    }

    template<typename T>
    std::optional<T> getProp(const std::string& name) const {
        auto it = props.find(name);
        if (it != props.end()) {
            try {
                return std::any_cast<T>(it->second);
            } catch (...) {
                return std::nullopt;
            }
        }
        return std::nullopt;
    }

    bool hasProp(const std::string& name) const {
        return props.find(name) != props.end();
    }
};

} // namespace MapleUI::Domain::Services::VirtualTree
