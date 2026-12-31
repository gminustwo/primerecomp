#include "MetroidPrime/Materials/NMaterialLavaFlow.hpp"

namespace NMaterialLavaFlow {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x0e407cf3, 0xdfde, 0x4cfd, 0xb8, 0x6c, 0xbe, 0x5d, 0x3e, 0x71, 0x2b, 0x89);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_params0_id() { return kMDI_CCH0; }
EMaterialDataId get_params1_id() { return kMDI_CCH1; }
EMaterialDataId get_params2_id() { return kMDI_CCH2; }
EMaterialDataId get_pattern_map_id() { return kMDI_TCH0; }
EMaterialDataId get_flow_map_id() { return kMDI_TCH1; }
EMaterialDataId get_gradient_map_id() { return kMDI_TCH2; }
EMaterialDataId get_temperature_map_id() { return kMDI_TCH3; }

} // namespace NMaterialLavaFlow
