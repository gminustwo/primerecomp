#include "Kyoto/Materials/NMaterialDeferredDecal.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialDecalCommon.hpp"

namespace NMaterialDeferredDecal {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x4af68cef, 0xe482, 0x4f8c, 0xbc, 0xf8, 0xb0, 0x53, 0xd2, 0xd4, 0xcf, 0xc6);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_albedo_color_id() { return kMDI_CCH2; }
EMaterialDataId get_instance_data_id() { return kMDI_XCH0; }
EMaterialDataId get_draw_call_params_id() { return kMDI_ECH0; }

rstl::single_ptr< CMaterialInstanceData >
build_instance_textures_mtrl(const TCachedToken< CGraphicsTextureToken >& albedo,
                             const TCachedToken< CGraphicsTextureToken >& normal) {
  CMaterialInstanceDataBuilder builder;
  builder.AddTextureToken(NMaterialDecalCommon::get_albedo_texture_id(), albedo, STextureUsageInfo())
      .AddTextureToken(NMaterialDecalCommon::get_normal_texture_id(), normal, STextureUsageInfo());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialDeferredDecal
