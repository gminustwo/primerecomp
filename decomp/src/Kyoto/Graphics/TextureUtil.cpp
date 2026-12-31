#include "Kyoto/Graphics/TextureUtil.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

namespace NTextureUtil {

CVector4f build_texture_size_params(const CGraphicsTextureToken& texture) {
  const float width = float(texture.GetWidth());
  const float height = float(texture.GetHeight());
  return CVector4f(width, height, FastReciprocalF(width), FastReciprocalF(height));
}

void compute_mip_dimension(uint width, uint height, uchar mip, uint& mipWidth, uint& mipHeight) {
  mipWidth = (width >> (mip & 31)) != 0 ? width >> (mip & 31) : 1;
  mipHeight = (height >> (mip & 31)) != 0 ? height >> (mip & 31) : 1;
}

bool size_match_2D(const CGraphicsTextureToken& texture, uint width, uint height) {
  return texture.GetWidth() == width && texture.GetHeight() == height;
}

bool size_match_3D(const CGraphicsTextureToken& texture, uint width, uint height, uint depth) {
  return texture.GetWidth() == width && texture.GetHeight() == height && texture.GetDepthRange().mCount == depth;
}

bool size_and_format_match_2D(const CGraphicsTextureToken& texture, ETextureFormat format, uint width, uint height) {
  return texture.GetFormat() == format && texture.GetWidth() == width && texture.GetHeight() == height;
}

bool size_and_format_match_3D(const CGraphicsTextureToken& texture, ETextureFormat format, uint width, uint height,
                              uint depth) {
  return texture.GetFormat() == format && texture.GetWidth() == width && texture.GetHeight() == height &&
         texture.GetDepthRange().mCount == depth;
}

} // namespace NTextureUtil
