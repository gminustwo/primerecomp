#include "Kyoto/Materials/NMaterialSpriteList.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"

namespace NMaterialSpriteList {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x6d402685, 0xdf7a, 0x46af, 0x88, 0x63, 0x03, 0xa6, 0x74, 0xcf, 0x93, 0x21);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_sample_data_id() { return kMDI_TCH0; }

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSLSM_Transformed);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_untransformed_instance(const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSLSM_Untransformed);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialSpriteList
