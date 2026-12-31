#include "MetroidPrime/Materials/NMaterialEnvFX.hpp"

namespace NMaterialEnvFX {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xbb08b5ad, 0x5f16, 0x4cca, 0x97, 0x90, 0xf3, 0x11, 0xb4, 0x45, 0x1c, 0x00);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_fx_mode_id() { return kMDI_SHID; }
EMaterialDataId get_gradient_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_flake_texture_id() { return kMDI_TCH1; }
EMaterialDataId get_params_id() { return kMDI_XCH1; }
EMaterialDataId get_grid_cell_data_id() { return kMDI_XCH0; }

} // namespace NMaterialEnvFX
