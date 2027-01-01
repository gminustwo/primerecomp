#include "Kyoto/Materials/NMaterialColorAccessibility.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

namespace NMaterialColorAccessibility {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x95b97f15, 0xf4cb, 0x4549, 0x87, 0xe1, 0xe4, 0x4d, 0x02, 0x36, 0x53, 0x95);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_source_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_color_lut_texture_id() { return kMDI_TCH1; }
EMaterialDataId get_color_lut_params_id() { return kMDI_CCH0; }

rstl::single_ptr< CMaterialInstanceData >
build_apply_color_lut_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& source,
                               const TCachedToken< CGraphicsTextureToken >& lut) {
  // From a color to the middle of its texel.
  float offset = 0.0f;
  float scale = 1.0f;
  if (const CGraphicsTextureToken* const texture = lut.GetLast()) {
    const float texel = FastReciprocalF(float(texture->GetWidth()));
    offset = texel * 0.5f;
    scale = 1.0f - texel;
  }
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, 0)
      .AddTextureRaw(kMDI_TCH0, source)
      .AddTextureToken(kMDI_TCH1, lut, STextureUsageInfo(0, ETextureFilter(1), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None))
      .AddColor(kMDI_CCH0, CColor4f(offset, scale, 0.0f, 0.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialColorAccessibility
