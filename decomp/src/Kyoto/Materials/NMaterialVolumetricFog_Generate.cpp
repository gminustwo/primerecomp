#include "Kyoto/Materials/NMaterialVolumetricFog_Generate.hpp"

namespace NMaterialVolumetricFog_Generate {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x5a4bb544, 0x073a, 0x4dbb, 0x91, 0x65, 0x2f, 0x1a, 0x90, 0x8e, 0xf2, 0xee);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialVolumetricFog_Generate
