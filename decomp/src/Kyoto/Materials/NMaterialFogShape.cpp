#include "Kyoto/Materials/NMaterialFogShape.hpp"

namespace NMaterialFogShape {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xfb3d754e, 0x1c63, 0x41f6, 0xb3, 0xd9, 0x77, 0x2a, 0xa9, 0x03, 0x85, 0x87);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_depth_texture_id() { return kMDI_TCH0; }

} // namespace NMaterialFogShape
