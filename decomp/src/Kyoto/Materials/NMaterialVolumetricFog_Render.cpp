#include "Kyoto/Materials/NMaterialVolumetricFog_Render.hpp"

namespace NMaterialVolumetricFog_Render {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x906d8adf, 0x5bed, 0x4f4d, 0x95, 0x32, 0x5f, 0x3f, 0x4a, 0xfb, 0xf4, 0x3c);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialVolumetricFog_Render
