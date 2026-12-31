#include "Kyoto/Materials/NMaterialTerrainClutterInstances.hpp"

#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"

namespace NMaterialTerrainClutterInstances {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x74564aca, 0xeb00, 0x46a1, 0x81, 0x65, 0x3f, 0xf0, 0x79, 0x56, 0xe5, 0x87);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_terrain_clutter_source_id() { return kMDI_SHDD; }

rstl::single_ptr< CMaterialInstanceData >
build_stream_out_material(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                          EClutterInstanceMode mode) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, mode).EmplaceComplexData< CMaterialStorageBufferData >(kMDI_SHDD, buffer);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialTerrainClutterInstances
