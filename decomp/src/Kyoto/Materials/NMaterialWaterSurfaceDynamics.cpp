#include "Kyoto/Materials/NMaterialWaterSurfaceDynamics.hpp"

namespace NMaterialWaterSurfaceDynamics {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x55a1355c, 0x9c84, 0x457f, 0x9b, 0x5c, 0x37, 0xe9, 0x3d, 0xac, 0x75, 0xbe);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_shader_mode_id() { return kMDI_SHID; }
EMaterialDataId get_current_state_texture_id0() { return kMDI_TCH0; }
EMaterialDataId get_current_state_texture_id1() { return kMDI_TCH1; }
EMaterialDataId get_current_state_texture_id2() { return kMDI_TCH2; }
EMaterialDataId get_flow_boundary_texture_id() { return kMDI_TCH3; }
EMaterialDataId get_params_id() { return kMDI_XCH0; }

} // namespace NMaterialWaterSurfaceDynamics
