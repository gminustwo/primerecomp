#include "MetroidPrime/Materials/NMaterialHeatDistortion.hpp"

namespace NMaterialHeatDistortion {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x0837220b, 0x39c1, 0x476d, 0x99, 0x96, 0x1b, 0xc0, 0x18, 0x12, 0x71, 0x49);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_mode_id() { return kMDI_SHID; }
EMaterialDataId get_screen_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_indirect_texture_id() { return kMDI_TCH1; }
EMaterialDataId get_params_id() { return kMDI_CCH0; }

} // namespace NMaterialHeatDistortion
