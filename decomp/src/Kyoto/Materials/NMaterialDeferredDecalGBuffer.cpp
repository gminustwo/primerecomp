#include "Kyoto/Materials/NMaterialDeferredDecalGBuffer.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialDeferredDecalGBuffer {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x0413ec9f, 0xb0b8, 0x415f, 0xb7, 0x22, 0xd2, 0x63, 0x8e, 0x24, 0xce, 0x5b);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_mode_id() { return kMDI_SHID; }
EMaterialDataId get_gbuffer_texture_id() { return kMDI_GBUF; }
EMaterialDataId get_normalspec_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_lightscale_texture_id() { return kMDI_TCH1; }

rstl::single_ptr< CMaterialInstanceData > build() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, 0)
      .AddTextureRaw(kMDI_GBUF, rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddTextureRaw(kMDI_TCH0, rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddTextureRaw(kMDI_TCH1, rstl::ncrc_ptr< CGraphicsTextureToken >());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialDeferredDecalGBuffer
