#include "Kyoto/Graphics/NTextureLUT.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CColorGradient.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/auto_ptr.hpp"

namespace NTextureLUT {

static inline uchar ToUnorm8(float value) { return uchar(int(CMath::Clamp(0.f, value, 1.f) * 255.f)); }

static inline rstl::ncrc_ptr< CGraphicsTextureToken > build_1D_texture(ETextureFormat format, uint width,
                                                                       const rstl::auto_ptr< uchar >& texels,
                                                                       ulong size, TFlags flags) {
  SBuildTextureParams params(ETextureType(1), format, EMultiSample(0), width, 1, 1, 0xff, 1,
                             flags.Has(kF_Writable) ? 2 : 0,
                             SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0), ETextureBorder(-1)));
  params.mMips.reserve(1);
  params.mMips.push_back(STextureMip(texels, size));
  return CGraphicsUtil::BuildTexture(params);
}

rstl::ncrc_ptr< CGraphicsTextureToken > build_1D_R8_UNORM_texture_for_spline(const CMayaSpline& spline, uint width,
                                                                             TFlags flags) {
  const uint count = width < 2 ? 1 : width;
  const float maxTime = spline.GetMaxTime();
  const float step = maxTime * FastReciprocalF(float(count - 1));
  const rstl::auto_ptr< uchar > texels(new ("NA", nullptr) uchar[count]);
  for (uint i = 0; i < count; ++i) {
    texels.get()[i] = ToUnorm8(spline.EvaluateAt(step * float(i), nullptr));
  }
  return build_1D_texture(kTFmt_R8Unorm, count, texels, count, flags);
}

rstl::ncrc_ptr< CGraphicsTextureToken > build_1D_RGBA8_UNORM_texture_for_gradient(const CColorGradient& gradient,
                                                                                  uint width, TFlags flags) {
  const uint count = width < 2 ? 1 : width;
  const float step = FastReciprocalF(float(count - 1));
  const uint size = count * 4;
  const rstl::auto_ptr< uchar > texels(new ("NA", nullptr) uchar[size]);
  for (uint i = 0; i < count; ++i) {
    const CColor4i color = CColor4i::FromColor4f(gradient.EvaluateAt(step * float(i)));
    texels.get()[i * 4] = color.GetRed();
    texels.get()[i * 4 + 1] = color.GetGreen();
    texels.get()[i * 4 + 2] = color.GetBlue();
    texels.get()[i * 4 + 3] = color.GetAlpha();
  }
  return build_1D_texture(flags.Has(kF_Srgb) ? kTFmt_Rgba8Srgb : kTFmt_Rgba8Unorm, count, texels, size, flags);
}

bool update_1D_R8_UNORM_texture_for_spline_blend(rstl::memory_array< uchar >& texels, const CMayaSpline& from,
                                                 const CMayaSpline& to, float blend) {
  const uint count = uint(texels.size()) == 0 ? 1 : uint(texels.size());
  if (from.GetKnotCount() == 0 || to.GetKnotCount() == 0) {
    return false;
  }
  const float step = FastReciprocalF(float(count - 1));
  const float fromMaxTime = from.GetMaxTime();
  const float toMaxTime = to.GetMaxTime();
  for (uint i = 0; i < count; ++i) {
    const float time = step * float(i);
    const float a = from.EvaluateAt(fromMaxTime * time, nullptr);
    const float b = to.EvaluateAt(toMaxTime * time, nullptr);
    texels[i] = ToUnorm8(a + (b - a) * blend);
  }
  return true;
}

} // namespace NTextureLUT
