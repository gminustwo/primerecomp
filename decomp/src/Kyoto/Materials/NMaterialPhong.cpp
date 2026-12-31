#include "Kyoto/Materials/NMaterialPhong.hpp"

namespace NMaterialPhong {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xdd96dc30, 0xcbd3, 0x455e, 0x81, 0x33, 0x57, 0x75, 0xa2, 0x9f, 0xb0, 0x92);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

bool is_phong_material(const CGuid& type) { return type == get_function_desc().mTypeId; }

} // namespace NMaterialPhong
