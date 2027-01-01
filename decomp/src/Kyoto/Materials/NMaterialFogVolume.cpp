#include "Kyoto/Materials/NMaterialFogVolume.hpp"

namespace NMaterialFogVolume {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x20c7590b, 0x8943, 0x4350, 0xb4, 0x42, 0xd2, 0x06, 0x07, 0x17, 0x07, 0x04);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialFogVolume
