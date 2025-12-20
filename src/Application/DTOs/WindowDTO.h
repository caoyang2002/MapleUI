

// ============================================================================
// src/Application/DTOs/WindowDTO.h
// ============================================================================
#pragma once
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/ValueObjects/Rectangle.h"
#include "../../Domain/ValueObjects/Style.h"
#include <string>
#include <optional>
#include <memory>

namespace MapleUI::Domain::Entities {
    class Window;
}

namespace MapleUI::Application::DTOs {

struct CreateWindowRequest {
    std::string title;
    int x = 100;
    int y = 100;
    unsigned width = 500;
    unsigned height = 400;
    std::optional<Domain::Entities::Window::Properties> properties;
    std::optional<Domain::ValueObjects::Style> style;
};

struct WindowDTO {
    Domain::Entities::WindowId id;
    std::string title;
    Domain::ValueObjects::Rectangle bounds;
    int state;

    static WindowDTO fromEntity(std::shared_ptr<Domain::Entities::Window> window) {
        WindowDTO dto;
        dto.id = window->getId();
        dto.title = window->getTitle();
        dto.bounds = window->getBounds();
        dto.state = static_cast<int>(window->getState());
        return dto;
    }
};

} // namespace MapleUI::Application::DTOs
