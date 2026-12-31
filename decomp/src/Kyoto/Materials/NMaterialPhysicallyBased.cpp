#include "Kyoto/Materials/NMaterialPhysicallyBased.hpp"

namespace NMaterialPhysicallyBased {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xe18a2123, 0xbe76, 0x497c, 0x80, 0x01, 0x9e, 0x16, 0x99, 0x46, 0x3f, 0x2f);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

bool is_physically_based_material(const CGuid& type) { return type == get_function_desc().mTypeId; }

} // namespace NMaterialPhysicallyBased
