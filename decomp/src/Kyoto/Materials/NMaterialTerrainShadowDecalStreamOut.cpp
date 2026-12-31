#include "Kyoto/Materials/NMaterialTerrainShadowDecalStreamOut.hpp"

namespace NMaterialTerrainShadowDecalStreamOut {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x6c23335b, 0x0601, 0x4d9c, 0xa6, 0xb8, 0x45, 0x9d, 0x8f, 0x70, 0xb5, 0x07);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialTerrainShadowDecalStreamOut
