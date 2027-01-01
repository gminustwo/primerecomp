#include "Kyoto/Materials/NMaterialSimpleDepth.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"

namespace NMaterialSimpleDepth {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x64be4bc7, 0x8f4f, 0x40b5, 0x80, 0x17, 0xf6, 0xad, 0xcb, 0x70, 0x0a, 0x68);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_sample_data_id() { return kMDI_TCH0; }

rstl::single_ptr< CMaterialInstanceData > build_depth_only_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSDSM_Transformed);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_depth_only_texture_alpha_test_instance(const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSDSM_Transformed_TextureAlphaTest);
  builder.AddTextureToken(kMDI_TCH0, texture, STextureUsageInfo());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialSimpleDepth
