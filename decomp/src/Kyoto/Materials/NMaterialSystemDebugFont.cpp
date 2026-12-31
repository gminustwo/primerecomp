#include "Kyoto/Materials/NMaterialSystemDebugFont.hpp"

namespace NMaterialSystemDebugFont {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x906152ea, 0x3f8c, 0x48f6, 0xb1, 0xa2, 0x36, 0x3a, 0x80, 0x8b, 0x8a, 0x43);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_font_texture_id() { return kMDI_TCH0; }

} // namespace NMaterialSystemDebugFont
