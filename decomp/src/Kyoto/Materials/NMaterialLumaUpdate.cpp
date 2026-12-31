#include "Kyoto/Materials/NMaterialLumaUpdate.hpp"

#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CVector4i.hpp"

namespace NMaterialLumaUpdate {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xe52c24fc, 0x6121, 0x403f, 0x8b, 0x8a, 0x4e, 0xb1, 0xf0, 0x46, 0x99, 0x55);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_params_data_id() { return kMDI_ECH0; }
EMaterialDataId get_coord_source_data_id() { return kMDI_XCH0; }
EMaterialDataId get_lightmap_source_data_id() { return kMDI_XCH1; }
EMaterialDataId get_frame_source_data_id() { return kMDI_DIMD; }

rstl::single_ptr< CMaterialInstanceData >
build_lightmap_update_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer, uint count,
                               uint count2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kLUSM_LightmapTileUpdate)
      .AddInt4(kMDI_ECH0, CVector4i(count, count2, 0, 0))
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, buffer);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_lightmap_texel_update_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                                     const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer2, uint count,
                                     uint count2, uint count3, uint count4) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kLUSM_LightmapTexelUpdate)
      .AddInt4(kMDI_ECH0, CVector4i(count, count2, count3, count4))
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH0, buffer)
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, buffer2);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_frame_update_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer, uint count,
                            uint count2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kLUSM_FrameTileUpdate)
      .AddInt4(kMDI_ECH0, CVector4i(count, count2, 0, 0))
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_DIMD, buffer);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialLumaUpdate
