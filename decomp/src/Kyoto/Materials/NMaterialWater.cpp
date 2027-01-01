#include "Kyoto/Materials/NMaterialWater.hpp"

namespace NMaterialWater {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x1244bc59, 0x6b95, 0x4bd0, 0x98, 0x32, 0xd6, 0x7e, 0xc6, 0x21, 0xce, 0x55);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_feature_flags_id() { return kMDI_ICH0; }
EMaterialDataId get_projected_lightmap_params_id() { return kMDI_CCH3; }
EMaterialDataId get_surface_params_id() { return kMDI_WATR; }
EMaterialDataId get_wave_params_id() { return kMDI_XCH0; }
EMaterialDataId get_rain_drop_params_id() { return kMDI_XCH1; }
EMaterialDataId get_normal_map_id() { return kMDI_TCH0; }
EMaterialDataId get_reflection_map_id() { return kMDI_TCH1; }
EMaterialDataId get_flow_map_id() { return kMDI_TCH2; }
EMaterialDataId get_source_flow_map_id() { return kMDI_TCH3; }
EMaterialDataId get_projected_lightmap_id() { return kMDI_TCH4; }
EMaterialDataId get_rain_drop_ripple_noise_id() { return kMDI_TCH5; }

} // namespace NMaterialWater
