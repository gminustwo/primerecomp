#include "Kyoto/Materials/NMaterialLightShafts.hpp"

namespace NMaterialLightShafts {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x4c2a7fcc, 0xa57e, 0x43de, 0xab, 0xd9, 0xb6, 0xed, 0x09, 0x47, 0xb7, 0x6a);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_sample_param_data_id() { return kMDI_CCH0; }
EMaterialDataId get_color_modulate_data_id() { return kMDI_CCH1; }

} // namespace NMaterialLightShafts
