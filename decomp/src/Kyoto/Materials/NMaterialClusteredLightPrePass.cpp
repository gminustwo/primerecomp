#include "Kyoto/Materials/NMaterialClusteredLightPrePass.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CClusteredLightingMaterialData.hpp"
#include "Kyoto/Materials/CDirectionalLightingMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialClusteredLightPrePass {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xe7bd3324, 0xd92b, 0x4a7d, 0xbd, 0x79, 0x10, 0xd1, 0x35, 0xf3, 0xb0, 0xdc);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_flags_material_data_id() { return kMDI_ICH0; }
EMaterialDataId get_depth_map_material_data_id() { return kMDI_ZBUF; }
EMaterialDataId get_gbuffer_material_data_id() { return kMDI_GBUF; }
EMaterialDataId get_gbuffer_flags_material_data_id() { return kMDI_GFLG; }

rstl::single_ptr< CMaterialInstanceData >
build_instance(const rstl::enum_bit_field< EFeatureFlag, int, EFeatureFlag(2) >& features,
               const rstl::ncrc_ptr< CGraphicsTextureToken >& depth,
               const rstl::ncrc_ptr< CGraphicsTextureToken >& gbuffer,
               const rstl::ncrc_ptr< CGraphicsTextureToken >& gbufferFlags,
               rstl::single_ptr< CClusteredLightingMaterialData >&& clusteredLights,
               rstl::single_ptr< CDirectionalLightingMaterialData >&& directionalLights) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_ICH0, features.GetBits())
      .AddTextureRaw(kMDI_ZBUF, depth)
      .AddTextureRaw(kMDI_GBUF, gbuffer)
      .AddTextureRaw(kMDI_GFLG, gbufferFlags)
      .AddComplexData(rstl::single_ptr< CMaterialData >(clusteredLights.release()))
      .AddComplexData(rstl::single_ptr< CMaterialData >(directionalLights.release()));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_partial_instance(const rstl::enum_bit_field< EFeatureFlag, int, EFeatureFlag(2) >& features,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& texture3) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_ICH0, features.GetBits())
      .AddTextureRaw(kMDI_ZBUF, texture)
      .AddTextureRaw(kMDI_GBUF, texture2)
      .AddTextureRaw(kMDI_GFLG, texture3);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialClusteredLightPrePass
