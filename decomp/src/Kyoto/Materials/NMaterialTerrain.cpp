#include "Kyoto/Materials/NMaterialTerrain.hpp"

namespace NMaterialTerrain {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xcd1c2300, 0xaf6e, 0x49c3, 0xb9, 0x02, 0x0c, 0xe9, 0x3e, 0xa2, 0xc9, 0xeb);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_feature_flags_id() { return kMDI_ICH0; }
EMaterialDataId get_terrain_uniform_id() { return kMDI_XCH0; }
EMaterialDataId get_terrain_shadow_decal_params_id() { return kMDI_XCH1; }
EMaterialDataId get_height_map_id() { return kMDI_TCH0; }
EMaterialDataId get_splat_map_id() { return kMDI_TCH1; }
EMaterialDataId get_static_base_color_id() { return kMDI_TCH2; }
EMaterialDataId get_static_metal_id() { return kMDI_TCH3; }
EMaterialDataId get_static_normal_id() { return kMDI_TCH4; }
EMaterialDataId get_splat_base_color_id() { return kMDI_BCLR; }
EMaterialDataId get_splat_normal_id() { return kMDI_NMAP; }
EMaterialDataId get_splat_metallic_id() { return kMDI_METL; }
EMaterialDataId get_render_static_geometry_id() { return kMDI_ICH1; }

} // namespace NMaterialTerrain
