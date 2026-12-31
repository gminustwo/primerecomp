#include "Kyoto/Materials/NMaterialMorphSprite.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NMaterialMorphSprite {

static const CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xafef9acd, 0xa266, 0x4217, 0x8a, 0x02, 0xe6, 0x4a, 0xd7, 0x7f, 0x86, 0x75);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_sample_data_id() { return kMDI_TCH0; }
EMaterialDataId get_lerp_value_data_id() { return kMDI_RCH0; }
EMaterialDataId get_uv_params_data_id() { return kMDI_CCH0; }
EMaterialDataId get_model_color_data_id() { return kMDI_CCH1; }

rstl::single_ptr< CMaterialInstanceData > build_transformed_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kMSSM_TransformedUntextured);
  builder.AddFloat(kMDI_RCH0, 0.0f).AddColor(kMDI_CCH0, skWhite).AddColor(kMDI_CCH1, skWhite);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_untransformed_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kMSSM_UntransformedUntextured);
  builder.AddFloat(kMDI_RCH0, 0.0f).AddColor(kMDI_CCH0, skWhite).AddColor(kMDI_CCH1, skWhite);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kMSSM_TransformedTextured);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo())
      .AddFloat(kMDI_RCH0, 0.0f)
      .AddColor(kMDI_CCH0, skWhite)
      .AddColor(kMDI_CCH1, skWhite);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_zoom_texture_sample_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kMSSM_TransformedTexturedZoom);
  builder.AddTextureRaw(kMDI_TCH0, texture)
      .AddFloat(kMDI_RCH0, 0.0f)
      .AddColor(kMDI_CCH0, skWhite)
      .AddColor(kMDI_CCH1, skWhite);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_untransformed_instance(const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kMSSM_UntransformedTextured);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo())
      .AddFloat(kMDI_RCH0, 0.0f)
      .AddColor(kMDI_CCH0, skWhite)
      .AddColor(kMDI_CCH1, skWhite);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialMorphSprite

CMaterialInstanceDataBuilder&
add_explicit_shader_id_mtrl_data(CMaterialInstanceDataBuilder& builder,
                                 NMaterialMorphSprite::EMorphSpriteShaderMode mode) {
  return builder.AddInt(kMDI_SHID, mode);
}
