#pragma once

#include "rstl/optional_object.hpp"

template < typename T >
class TCachedToken;
class CGraphicsTextureToken;

// Changes the finished picture's colors for players who see some of them alike.
namespace NColorAccessibilityProduction {
enum EColorBlindType : int { kCBT_NotSet = -1, kCBT_None }; // the others are numbers: three modes in three strengths

EColorBlindType get_color_blind_type();
bool is_color_blind_lut_valid();
TCachedToken< CGraphicsTextureToken >& get_color_blind_LUT();
void send_color_blind_change_to_renderer(EColorBlindType type,
                                         rstl::optional_object< TCachedToken< CGraphicsTextureToken > >&& lut);
} // namespace NColorAccessibilityProduction
