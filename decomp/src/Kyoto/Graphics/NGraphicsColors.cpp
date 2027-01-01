#include "Kyoto/Graphics/NGraphicsColors.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NGraphicsColors {

CColor4f get_error_color_sRGB() { return CColor4f(1.0f, 0.439f, 1.0f, 1.0f); }

CColor4f get_error_color_linear() { return CGraphicsMath::SRGB_To_Linear(get_error_color_sRGB()); }

} // namespace NGraphicsColors
