#include "MetroidPrime/Materials/NMaterialInterference.hpp"

namespace NMaterialInterference {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xa34c0551, 0x53fc, 0x4a01, 0xb1, 0xa9, 0xc3, 0xcc, 0xab, 0xeb, 0x6a, 0x93);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_screen_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_bars_texture_id() { return kMDI_TCH1; }
EMaterialDataId get_clouds_texture_id() { return kMDI_TCH2; }
EMaterialDataId get_params1_id() { return kMDI_CCH1; }
EMaterialDataId get_params2_id() { return kMDI_CCH2; }
EMaterialDataId get_params3_id() { return kMDI_CCH3; }
EMaterialDataId get_params4_id() { return kMDI_CCH4; }

} // namespace NMaterialInterference
