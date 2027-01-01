#include "Kyoto/Graphics/NFrameBufferUtil.hpp"

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Math/CVector2i.hpp"

namespace NFrameBufferUtil {

bool size_match_2D(const CGraphicsFrameBufferToken& frameBuffer, uint width, uint height) {
  return frameBuffer.GetViewportDimensions() == CVector2i(width, height);
}

bool size_and_color_format_match_2D(const CGraphicsFrameBufferToken& frameBuffer, ETextureFormat format, uint width,
                                    uint height) {
  return frameBuffer.GetViewportDimensions() == CVector2i(width, height) &&
         frameBuffer.GetColorAttachmentCount() != 0 && frameBuffer.GetColorAttachment(0)->GetFormat() == format;
}

bool size_and_depth_format_match_2D(const CGraphicsFrameBufferToken& frameBuffer, ETextureFormat format, uint width,
                                    uint height) {
  if (!(frameBuffer.GetViewportDimensions() == CVector2i(width, height))) {
    return false;
  }
  const bool hasDepth = frameBuffer.GetDepthAttachment().get() != nullptr; // let go of before it is asked for again
  return hasDepth && frameBuffer.GetDepthAttachment()->GetFormat() == format;
}

} // namespace NFrameBufferUtil
