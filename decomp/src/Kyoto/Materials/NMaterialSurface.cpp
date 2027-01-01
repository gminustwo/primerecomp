#include "Kyoto/Materials/NMaterialSurface.hpp"

namespace NMaterialSurface {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x96bbac94, 0x54e6, 0x40d2, 0x93, 0x8d, 0x62, 0x5a, 0x31, 0x75, 0xcb, 0xdf);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

bool is_surface_material(const CGuid& type) { return type == get_function_desc().mTypeId; }

} // namespace NMaterialSurface
