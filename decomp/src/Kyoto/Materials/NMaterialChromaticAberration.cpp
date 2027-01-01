#include "Kyoto/Materials/NMaterialChromaticAberration.hpp"

namespace NMaterialChromaticAberration {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xe19906a7, 0xd9b4, 0x415d, 0xbf, 0xfc, 0x59, 0x33, 0x3f, 0x67, 0x70, 0x29);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_params_id() { return kMDI_CCH0; }

} // namespace NMaterialChromaticAberration
