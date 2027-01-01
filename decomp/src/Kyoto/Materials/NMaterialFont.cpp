#include "Kyoto/Materials/NMaterialFont.hpp"

#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"

namespace NMaterialFont {

static const STextureUsageInfo skTextureUsage(0, ETextureFilter(1), kTW_Wrap, kTW_Wrap, kTW_None, kTB_None);

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x1a01ee13, 0x2537, 0x46a6, 0x93, 0x08, 0xea, 0xcb, 0xcd, 0xc2, 0x4a, 0x0c);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_color_id() { return kMDI_CCH0; }
EMaterialDataId get_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_flags_id() { return kMDI_ICH0; }
EMaterialDataId get_outline_width_id() { return kMDI_RCH0; }

rstl::single_ptr< CMaterialInstanceData >
build_font_instance(const TMaterialFlags& flags, const CColor4f& color, int outlineSize,
                    const TCachedToken< CGraphicsTextureToken >& texture, const TFeatureFlags& features) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_ICH0, features.GetBits())
      .AddColor(kMDI_CCH0, color)
      .AddTextureToken(kMDI_TCH0, texture, skTextureUsage);
  if (outlineSize > 0) {
    builder.AddFloat(kMDI_RCH0, float(outlineSize) / 255.f);
  }
  return builder.Finalize(get_function_desc().mTypeId, flags);
}

rstl::single_ptr< CMaterialInstanceData >
build_font_instance(const TMaterialFlags& flags, const CColor4f& color, int outlineSize,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, const TFeatureFlags& features) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_ICH0, features.GetBits())
      .AddColor(kMDI_CCH0, color)
      .AddTextureRaw(kMDI_TCH0, texture, skTextureUsage);
  if (outlineSize > 0) {
    builder.AddFloat(kMDI_RCH0, float(outlineSize) / 255.f);
  }
  return builder.Finalize(get_function_desc().mTypeId, flags);
}

} // namespace NMaterialFont
