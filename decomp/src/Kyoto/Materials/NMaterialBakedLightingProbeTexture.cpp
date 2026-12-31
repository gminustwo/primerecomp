#include "Kyoto/Materials/NMaterialBakedLightingProbeTexture.hpp"

namespace NMaterialBakedLightingProbeTexture {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x761388bc, 0x974e, 0x4b92, 0xb0, 0x0d, 0xc3, 0x12, 0xe8, 0x9c, 0xd8, 0x68);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialBakedLightingProbeTexture
