#include "Kyoto/Materials/NMaterialLightPrePass.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CLightMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialLightPrePass {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xb701385a, 0x073a, 0x4d48, 0x92, 0xc1, 0x42, 0x54, 0x42, 0x79, 0x36, 0xa4);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_gbuffer_material_data_id() { return kMDI_GBUF; }
EMaterialDataId get_depth_map_material_data_id() { return kMDI_ZBUF; }
EMaterialDataId get_enable_luma2_attn_data_id() { return kMDI_XCH0; }
EMaterialDataId get_light_data_id() { return kMDI_LIT; }

rstl::single_ptr< CMaterialInstanceData >
build_light_pre_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& gbuffer,
                              const rstl::ncrc_ptr< CGraphicsTextureToken >& depth) {
  CMaterialInstanceDataBuilder builder;
  builder.AddTextureRaw(kMDI_GBUF, gbuffer)
      .AddTextureRaw(kMDI_ZBUF, depth)
      .EmplaceComplexData< CLightMaterialData >(kMDI_LIT, 32);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialLightPrePass
