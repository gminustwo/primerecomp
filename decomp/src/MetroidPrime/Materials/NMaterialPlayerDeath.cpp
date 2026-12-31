#include "MetroidPrime/Materials/NMaterialPlayerDeath.hpp"

namespace NMaterialPlayerDeath {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x2d612ec9, 0x4600, 0x4ab4, 0xb2, 0x80, 0x11, 0xdc, 0x5e, 0xb3, 0x86, 0xd7);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_params0_id() { return kMDI_CCH0; }
EMaterialDataId get_params1_id() { return kMDI_CCH1; }

} // namespace NMaterialPlayerDeath
