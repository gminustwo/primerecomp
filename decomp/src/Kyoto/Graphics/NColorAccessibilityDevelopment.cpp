#include "Kyoto/Graphics/NColorAccessibilityDevelopment.hpp"

namespace NColorAccessibilityDevelopment {
EColorBlindType sColorBlindType = kCBT_NotSet;

void set_color_blind_type(EColorBlindType type) { sColorBlindType = type; }

EColorBlindType get_color_blind_type() { return sColorBlindType; }
} // namespace NColorAccessibilityDevelopment
