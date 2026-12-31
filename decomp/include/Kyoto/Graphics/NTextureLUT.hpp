#pragma once

#include "rstl/enum_bit_field.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CColorGradient;
class CGraphicsTextureToken;
class CMayaSpline;

// Curves and gradients as textures. The names of the values are guesses.
namespace NTextureLUT {
enum EFlag { kF_Writable, kF_Srgb, kF_Count };
typedef rstl::enum_bit_field< EFlag, uchar, kF_Count > TFlags;

rstl::ncrc_ptr< CGraphicsTextureToken > build_1D_R8_UNORM_texture_for_spline(const CMayaSpline& spline, uint width,
                                                                             TFlags flags);
rstl::ncrc_ptr< CGraphicsTextureToken > build_1D_RGBA8_UNORM_texture_for_gradient(const CColorGradient& gradient,
                                                                                  uint width, TFlags flags);
// False when one of them is empty.
bool update_1D_R8_UNORM_texture_for_spline_blend(rstl::memory_array< uchar >& texels, const CMayaSpline& from,
                                                 const CMayaSpline& to, float blend);
} // namespace NTextureLUT
