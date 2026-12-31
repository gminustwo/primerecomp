#include "Kyoto/Materials/NMaterialShadowDecalRender.hpp"

namespace NMaterialShadowDecalRender {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x86a61da7, 0x8113, 0x4610, 0x96, 0xf3, 0xc9, 0x6d, 0xd4, 0x16, 0x3d, 0xad);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_mode_id() { return kMDI_SHID; }
EMaterialDataId get_geometry_params_id() { return kMDI_XCH0; }
EMaterialDataId get_screenspace_params_id() { return kMDI_XCH1; }
EMaterialDataId get_decal_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_screen_depth_texture_id() { return kMDI_TCH1; }

EMaterialFlag get_use_geometry_flag() { return kMF_MFC0; }

} // namespace NMaterialShadowDecalRender
