#include "MetroidPrime/Materials/NMaterialGuiMap.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NMaterialGuiMap {

static const CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x9b183b0f, 0xca7f, 0x44fa, 0xb6, 0x63, 0xa7, 0xa2, 0x2e, 0x4e, 0x07, 0x35);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_sample_data_id() { return kMDI_TCH0; }
EMaterialDataId get_color_blind_texture_data_id() { return kMDI_TCH1; }
EMaterialDataId get_scalar_params_data_id() { return kMDI_CCH0; }
EMaterialDataId get_color_data_id() { return kMDI_CCH1; }
EMaterialDataId get_sprite_position_data_id() { return kMDI_CCH2; }
EMaterialDataId get_map_refresh_data_id() { return kMDI_CCH3; }
EMaterialDataId get_map_cell_refresh_data_id() { return kMDI_CCH4; }
EMaterialDataId get_map_energy_divergence_data_id() { return kMDI_CCH5; }

rstl::single_ptr< CMaterialInstanceData > build_color_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderContent);
  builder.AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_lit_color_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderContentLit);
  builder.AddColor(kMDI_CCH1, color)
      .AddColor(kMDI_CCH0, CColor4f(1.0f, 1.0f, 1.0f, 0.0f))
      .AddColor(kMDI_CCH3, CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
      .AddColor(kMDI_CCH4, CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
      .AddColor(kMDI_CCH5, CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

// The map's picture is set later.
rstl::single_ptr< CMaterialInstanceData > build_map_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderMap);
  builder.AddTextureRaw(kMDI_TCH0, rstl::ncrc_ptr< CGraphicsTextureToken >()).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_map_color_blind_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderMapColorBlind);
  builder.AddTextureRaw(kMDI_TCH0, rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddColor(kMDI_CCH1, color)
      .AddColor(kMDI_CCH0, CColor4f(1.0f, 1.0f, 1.0f, 0.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_doors_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderDoors);
  builder.AddColor(kMDI_CCH0, CColor4f(1.0f, 1.0f, 1.0f, 0.0f)).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_icons_instance(const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderIcons);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo())
      .AddColor(kMDI_CCH1, skWhite)
      .AddColor(kMDI_CCH0, CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
      .AddColor(kMDI_CCH2, CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_basis_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderBasis);
  builder.AddColor(kMDI_CCH0, CColor4f(1.0f, 1.0f, 1.0f, 0.0f)).AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_world_hex_surface_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderWorldHexSurface);
  builder.AddColor(kMDI_CCH1, CColor4f(1.0f, 1.0f, 1.0f, 0.0f))
      .AddColor(kMDI_CCH0, CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
      .AddColor(kMDI_CCH2, CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
      .AddColor(kMDI_CCH3, CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
      .AddColor(kMDI_CCH4, CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
      .AddColor(kMDI_CCH5, CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_world_hex_outline_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderWorldHexOutline);
  builder.AddColor(kMDI_CCH1, CColor4f(1.0f, 1.0f, 1.0f, 0.0f))
      .AddColor(kMDI_CCH0, CColor4f(1.0f, 1.0f, 1.0f, 1.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_textured_untransformed_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                      const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_RenderTextureUntransformed);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo())
      .AddColor(kMDI_CCH0, skWhite)
      .AddColor(kMDI_CCH1, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_clear_color_and_depth_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kGMSM_ClearColorAndDepth);
  builder.AddColor(kMDI_CCH1, CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialGuiMap
