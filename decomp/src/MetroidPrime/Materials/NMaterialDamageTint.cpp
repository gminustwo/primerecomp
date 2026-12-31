#include "MetroidPrime/Materials/NMaterialDamageTint.hpp"

namespace NMaterialDamageTint {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x9c6c1f48, 0x527d, 0x4ef7, 0xb9, 0x0e, 0x3f, 0x21, 0x21, 0xaa, 0x62, 0x88);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_mode_id() { return kMDI_SHID; }
EMaterialDataId get_params_id() { return kMDI_CCH0; }

} // namespace NMaterialDamageTint
