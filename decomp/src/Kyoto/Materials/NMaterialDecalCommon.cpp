#include "Kyoto/Materials/NMaterialDecalCommon.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialDecalCommon {

EMaterialDataId get_depth_texture_id() { return kMDI_ZBUF; }
EMaterialDataId get_albedo_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_normal_texture_id() { return kMDI_TCH1; }
EMaterialDataId get_spec_texture_id() { return kMDI_TCH2; }
EMaterialDataId get_gbuffer_texture_id() { return kMDI_TCH3; }
EMaterialDataId get_gbuffer_flags_texture_id() { return kMDI_TCH4; }
EMaterialDataId get_material_transform_id() { return kMDI_CCH0; }
EMaterialDataId get_view_to_decal_transform_id() { return kMDI_MCH0; }
EMaterialDataId get_decal_params_id() { return kMDI_CCH1; }

rstl::single_ptr< CMaterialInstanceData > build_common_mtrl() {
  CMaterialInstanceDataBuilder builder;
  return builder.AddTextureRaw(kMDI_ZBUF, rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddTextureRaw(kMDI_TCH3, rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddTextureRaw(kMDI_TCH4, rstl::ncrc_ptr< CGraphicsTextureToken >())
      .Finalize(skUnknownMaterialId, TMaterialFlags());
}

} // namespace NMaterialDecalCommon
