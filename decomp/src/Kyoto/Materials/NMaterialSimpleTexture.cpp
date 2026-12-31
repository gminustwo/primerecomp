#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/vector.hpp"

namespace NMaterialSimpleTexture {

static rstl::single_ptr< CMaterialInstanceData >
BuildFromData(ESimpleTextureShaderMode mode, rstl::single_ptr< CMaterialTextureData >&& texture,
              const CColor4f& color) {
  CMaterialData* modeData = new ("NA", nullptr) CMaterialIntData(kMDI_SHID, mode);
  CMaterialData* colorData = new ("NA", nullptr) CMaterialColorData(kMDI_CCH1, color);
  CMaterialData* const items[] = {modeData, colorData, texture.release()};
  rstl::vector< CMaterialData* > data(items, items + 3, rstl::rmemory_allocator());
  return rstl::single_ptr< CMaterialInstanceData >(new ("NA", nullptr) CMaterialInstanceData_Sorted(
      get_function_desc().mTypeId, TMaterialFlags(), rstl::move(data)));
}

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x7e0d73f9, 0x1d8b, 0x4258, 0x82, 0xeb, 0xaa, 0xfc, 0x5d, 0x6f, 0xbd, 0xdc);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_sample_data_id() { return kMDI_TCH0; }
EMaterialDataId get_texcoord_anim_data_id() { return kMDI_CCH0; }
EMaterialDataId get_color_sample_data_id() { return kMDI_CCH1; }
EMaterialDataId get_mip_level_data_id() { return kMDI_RCH0; }

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_untransformed_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Untransformed);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_opaque_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_AlphaIgnore);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                        const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate);
  builder.AddTextureRaw(kMDI_TCH0, texture).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                        const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo()).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                        const CColor4f& color, const STextureUsageInfo& usage) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate);
  builder.AddTextureToken(kMDI_TCH0, texture, usage).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_uniform_alpha_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                      const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate_UniformAlpha);
  builder.AddTextureRaw(kMDI_TCH0, texture).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_untransformed_instance(rstl::single_ptr< CMaterialTextureData >&& texture,
                                                      const CColor4f& color) {
  return BuildFromData(ESimpleTextureShaderMode(11), rstl::move(texture), color);
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_untransformed_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                      const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Untransformed_UniformColorModulate);
  builder.AddTextureRaw(kMDI_TCH0, texture).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_single_channel_texture_sample_mod_color_untransformed_instance(
    rstl::single_ptr< CMaterialTextureData >&& texture, const CColor4f& color) {
  return BuildFromData(ESimpleTextureShaderMode(12), rstl::move(texture), color);
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_alpha_tested_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                                     const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate_AlphaTest);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo()).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_output_srgb_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_OutputSRGB);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_transform_texture_sample_mod_color_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                  const CVector4f& params, const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate_TexCoordAnim);
  builder.AddTextureRaw(kMDI_TCH0, texture)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_transform_texture_sample_mod_color_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                                  const CVector4f& params, const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate_TexCoordAnim);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo())
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_transform_texture_sample_mod_color_mip_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                                      const CVector4f& params, const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSTSM_Transformed_UniformColorModulate_TexCoordAnim_MipLevel);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo())
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH1, color)
      .AddFloat(kMDI_RCH0, 0.0f);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialSimpleTexture
