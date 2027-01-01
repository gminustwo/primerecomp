#include "Kyoto/Materials/NMaterialTerrainOverlay.hpp"

namespace NMaterialTerrainOverlay {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x60f6d580, 0x5a7f, 0x4871, 0xbc, 0xda, 0xf7, 0x2e, 0xc4, 0x48, 0x80, 0xb8);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_overlay_color_id() { return kMDI_CCH0; }
EMaterialDataId get_overlay_params_id() { return kMDI_CCH1; }
EMaterialDataId get_render_wire_frame() { return kMDI_ICH0; }
EMaterialDataId get_render_splat_highlight() { return kMDI_ICH1; }

} // namespace NMaterialTerrainOverlay
