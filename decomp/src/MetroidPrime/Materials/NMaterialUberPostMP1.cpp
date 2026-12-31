#include "MetroidPrime/Materials/NMaterialUberPostMP1.hpp"

namespace NMaterialUberPostMP1 {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xf335fbd6, 0xdc44, 0x4cd0, 0x84, 0x7b, 0xd7, 0x0f, 0x0a, 0xe5, 0xe5, 0x4d);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_bloom_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_framebuffer_texture_id() { return kMDI_TCH1; }

EMaterialFlag get_additive_damage_signal_flag() { return kMF_MFC0; }

EMaterialDataId get_radial_damage_tint_color_id() { return kMDI_CCH0; }

} // namespace NMaterialUberPostMP1
