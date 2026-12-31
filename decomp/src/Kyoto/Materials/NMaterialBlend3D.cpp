#include "Kyoto/Materials/NMaterialBlend3D.hpp"

namespace NMaterialBlend3D {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x356edcb4, 0x900d, 0x4df8, 0xbd, 0x1e, 0xa4, 0x51, 0x3d, 0x08, 0x4d, 0x93);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_output_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_input_texture_0_data_id() { return kMDI_TCH1; }
EMaterialDataId get_input_texture_1_data_id() { return kMDI_TCH2; }
EMaterialDataId get_input_texture_2_data_id() { return kMDI_TCH3; }
EMaterialDataId get_input_texture_3_data_id() { return kMDI_TCH4; }
EMaterialDataId get_blend_params_data_id() { return kMDI_XCH0; }

} // namespace NMaterialBlend3D
