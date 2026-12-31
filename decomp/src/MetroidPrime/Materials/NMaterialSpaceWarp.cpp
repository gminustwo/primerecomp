#include "MetroidPrime/Materials/NMaterialSpaceWarp.hpp"

namespace NMaterialSpaceWarp {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x5d4a2aee, 0x5c33, 0x419b, 0xaf, 0x81, 0x98, 0x21, 0x35, 0xb2, 0xab, 0x63);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_mode_id() { return kMDI_SHID; }
EMaterialDataId get_screen_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_indirect_texture_id() { return kMDI_TCH1; }
EMaterialDataId get_params_id() { return kMDI_CCH0; }

} // namespace NMaterialSpaceWarp
