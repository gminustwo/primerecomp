#include "Kyoto/Materials/NMaterialVariableRateShading.hpp"

namespace NMaterialVariableRateShading {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x07a6616c, 0x2222, 0x45ba, 0x9e, 0x93, 0x13, 0x25, 0x14, 0xe2, 0xd9, 0x85);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId color_texture_id() { return kMDI_TCH0; }
EMaterialDataId depth_texture_id() { return kMDI_TCH1; }

} // namespace NMaterialVariableRateShading
