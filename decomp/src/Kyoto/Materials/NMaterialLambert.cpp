#include "Kyoto/Materials/NMaterialLambert.hpp"

namespace NMaterialLambert {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x898c2b55, 0xfce5, 0x4307, 0x82, 0xa8, 0x74, 0x8c, 0x5d, 0x7e, 0x80, 0xf7);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

bool is_lambert_material(const CGuid& type) { return type == get_function_desc().mTypeId; }

} // namespace NMaterialLambert
