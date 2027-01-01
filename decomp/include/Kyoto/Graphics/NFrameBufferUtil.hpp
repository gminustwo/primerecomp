#pragma once

#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "types.h"

class CGraphicsFrameBufferToken;

namespace NFrameBufferUtil {
bool size_match_2D(const CGraphicsFrameBufferToken& frameBuffer, uint width, uint height);
bool size_and_color_format_match_2D(const CGraphicsFrameBufferToken& frameBuffer, ETextureFormat format, uint width,
                                    uint height);
bool size_and_depth_format_match_2D(const CGraphicsFrameBufferToken& frameBuffer, ETextureFormat format, uint width,
                                    uint height);
} // namespace NFrameBufferUtil
