#include "Kyoto/Materials/NMaterialTextureReduce.hpp"

namespace NMaterialTextureReduce {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x11322cb4, 0x70b3, 0x42f7, 0xb7, 0x00, 0xa0, 0x3c, 0xe4, 0x5a, 0x89, 0xac);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_id() { return kMDI_TCH0; }

} // namespace NMaterialTextureReduce
