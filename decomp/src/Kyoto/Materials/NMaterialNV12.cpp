#include "Kyoto/Materials/NMaterialNV12.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialNV12 {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x1934e83a, 0x83bc, 0x4128, 0x8c, 0x57, 0xa7, 0x01, 0x7f, 0x4b, 0x98, 0x08);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_nv12_L_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_nv12_UV_texture_data_id() { return kMDI_TCH1; }
EMaterialDataId get_nv12_color_transform_data_id() { return kMDI_MCH0; }

rstl::single_ptr< CMaterialInstanceData >
build_nv12_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2, const CMatrix4f& value) {
  CMaterialInstanceDataBuilder builder;
  builder.AddTextureRaw(kMDI_TCH0, texture).AddTextureRaw(kMDI_TCH1, texture2).AddMatrix4(kMDI_MCH0, value);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialNV12
