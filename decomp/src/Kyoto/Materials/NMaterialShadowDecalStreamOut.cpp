#include "Kyoto/Materials/NMaterialShadowDecalStreamOut.hpp"

namespace NMaterialShadowDecalStreamOut {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x76ee605a, 0x4913, 0x4523, 0x8f, 0xe7, 0x48, 0x77, 0x37, 0xb6, 0xf8, 0x85);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_params_id() { return kMDI_XCH0; }

} // namespace NMaterialShadowDecalStreamOut
