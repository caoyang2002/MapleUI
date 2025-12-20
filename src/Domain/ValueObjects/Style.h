

// ============================================================================
// src/Domain/ValueObjects/Style.h
// ============================================================================
#pragma once
#include "Color.h"
#include "Font.h"
#include <optional>

namespace MapleUI::Domain::ValueObjects {

class Style {
private:
    std::optional<Color> backgroundColor_;
    std::optional<Color> foregroundColor_;
    std::optional<Font> font_;
    std::optional<int> borderWidth_;
    std::optional<Color> borderColor_;
    std::optional<int> borderRadius_;
    std::optional<int> padding_;
    std::optional<int> margin_;

public:
    Style() = default;

    Style withBackgroundColor(Color color) const {
        Style newStyle = *this;
        newStyle.backgroundColor_ = color;
        return newStyle;
    }

    Style withForegroundColor(Color color) const {
        Style newStyle = *this;
        newStyle.foregroundColor_ = color;
        return newStyle;
    }

    Style withFont(Font font) const {
        Style newStyle = *this;
        newStyle.font_ = font;
        return newStyle;
    }

    Style withBorder(int width, Color color) const {
        Style newStyle = *this;
        newStyle.borderWidth_ = width;
        newStyle.borderColor_ = color;
        return newStyle;
    }

    Style withBorderRadius(int radius) const {
        Style newStyle = *this;
        newStyle.borderRadius_ = radius;
        return newStyle;
    }

    Style withPadding(int padding) const {
        Style newStyle = *this;
        newStyle.padding_ = padding;
        return newStyle;
    }

    Style withMargin(int margin) const {
        Style newStyle = *this;
        newStyle.margin_ = margin;
        return newStyle;
    }

    std::optional<Color> getBackgroundColor() const { return backgroundColor_; }
    std::optional<Color> getForegroundColor() const { return foregroundColor_; }
    std::optional<Font> getFont() const { return font_; }
    std::optional<int> getBorderWidth() const { return borderWidth_; }
    std::optional<Color> getBorderColor() const { return borderColor_; }
    std::optional<int> getBorderRadius() const { return borderRadius_; }
    std::optional<int> getPadding() const { return padding_; }
    std::optional<int> getMargin() const { return margin_; }

    bool operator==(const Style& other) const {
        return backgroundColor_ == other.backgroundColor_ &&
               foregroundColor_ == other.foregroundColor_ &&
               font_ == other.font_ &&
               borderWidth_ == other.borderWidth_ &&
               borderColor_ == other.borderColor_ &&
               borderRadius_ == other.borderRadius_ &&
               padding_ == other.padding_ &&
               margin_ == other.margin_;
    }

    bool operator!=(const Style& other) const {
        return !(*this == other);
    }

    Style merge(const Style& other) const {
        Style result = *this;

        if (other.backgroundColor_) result.backgroundColor_ = other.backgroundColor_;
        if (other.foregroundColor_) result.foregroundColor_ = other.foregroundColor_;
        if (other.font_) result.font_ = other.font_;
        if (other.borderWidth_) result.borderWidth_ = other.borderWidth_;
        if (other.borderColor_) result.borderColor_ = other.borderColor_;
        if (other.borderRadius_) result.borderRadius_ = other.borderRadius_;
        if (other.padding_) result.padding_ = other.padding_;
        if (other.margin_) result.margin_ = other.margin_;

        return result;
    }
};

} // namespace MapleUI::Domain::ValueObjects
