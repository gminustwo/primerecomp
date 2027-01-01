#include "Kyoto/Materials/NMaterialAdvancedDepth.hpp"

#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CViewportMulticastDepthData.hpp"

namespace NMaterialAdvancedDepth {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x0da35443, 0xb846, 0x434a, 0x8a, 0x22, 0x2c, 0x4c, 0xdf, 0x19, 0xad, 0x6d);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_cascaded_depth_data_id() { return kMDI_MCDD; }

rstl::single_ptr< CMaterialInstanceData > build_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.EmplaceComplexData< CViewportMulticastDepthData >(kMDI_MCDD,
                                                            CViewportMulticastDepthData::EDepthType(0));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialAdvancedDepth
