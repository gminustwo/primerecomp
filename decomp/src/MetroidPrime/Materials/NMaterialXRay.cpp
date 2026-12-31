#include "MetroidPrime/Materials/NMaterialXRay.hpp"

namespace NMaterialXRay {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xeb49726c, 0x7061, 0x4d65, 0xbf, 0xea, 0x9d, 0xab, 0xdf, 0xe1, 0x6b, 0xc9);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_screen_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_params0_id() { return kMDI_CCH0; }
EMaterialDataId get_params1_id() { return kMDI_CCH1; }
EMaterialDataId get_params2_id() { return kMDI_CCH2; }
EMaterialDataId get_params3_id() { return kMDI_CCH3; }
EMaterialDataId get_params4_id() { return kMDI_CCH4; }
EMaterialDataId get_params5_id() { return kMDI_CCH5; }
EMaterialDataId get_params6_id() { return kMDI_CCH6; }
EMaterialDataId get_params7_id() { return kMDI_DYIN; }

} // namespace NMaterialXRay
