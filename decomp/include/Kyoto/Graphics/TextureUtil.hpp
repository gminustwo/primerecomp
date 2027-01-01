#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"

class CVector4f;

namespace NTextureUtil {
bool size_match_2D(const CGraphicsTextureToken& texture, uint width, uint height);
bool size_match_3D(const CGraphicsTextureToken& texture, uint width, uint height, uint depth);
void compute_mip_dimension(uint width, uint height, uchar mip, uint& mipWidth, uint& mipHeight);
bool size_and_format_match_2D(const CGraphicsTextureToken& texture, ETextureFormat format,
                              uint width, uint height);
bool size_and_format_match_3D(const CGraphicsTextureToken& texture, ETextureFormat format,
                              uint width, uint height, uint depth);
CVector4f build_texture_size_params(const CGraphicsTextureToken& texture);
} // namespace NTextureUtil
