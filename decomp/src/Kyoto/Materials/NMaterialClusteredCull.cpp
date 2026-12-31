#include "Kyoto/Materials/NMaterialClusteredCull.hpp"

#include "Kyoto/Materials/CClusteredCullMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CVector3i.hpp"

namespace NMaterialClusteredCull {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x9914be39, 0x90ec, 0x4143, 0x9c, 0xc0, 0xd0, 0x9a, 0xbf, 0x1d, 0x38, 0x62);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

CVector3i get_dispatch_local_size() { return CVector3i::FromXYZ(16, 2, 1); }

EMaterialDataId get_cull_material_data_id() { return kMDI_XCH0; }

rstl::single_ptr< CMaterialInstanceData > build_raster_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.EmplaceComplexData< CClusteredCullMaterialData >(kMDI_XCH0, CClusteredCullMaterialData::EMode(0));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialClusteredCull
