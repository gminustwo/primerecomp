#pragma once

// A choice for the developers, which nothing looks at in the finished game.
namespace NColorAccessibilityDevelopment {
enum EColorBlindType : int { kCBT_NotSet = -1 };

void set_color_blind_type(EColorBlindType type);
EColorBlindType get_color_blind_type();
} // namespace NColorAccessibilityDevelopment
