

// ============================================================================
// src/Application/DTOs/WidgetDTO.h
// ============================================================================
#pragma once
#include "../../Domain/Entities/WidgetId.h"
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/ValueObjects/Rectangle.h"
#include <string>

namespace MapleUI::Application::DTOs {

struct WidgetDTO {
    Domain::Entities::WidgetId id;
    int type;
    Domain::ValueObjects::Rectangle bounds;
    bool visible;
    bool enabled;
};

struct AddWidgetRequest {
    Domain::Entities::WindowId windowId;
    WidgetDTO widget;
};

} // namespace MapleUI::Application::DTOs
