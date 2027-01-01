#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialTerrain {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_feature_flags_id();
EMaterialDataId get_terrain_uniform_id();
EMaterialDataId get_terrain_shadow_decal_params_id();
EMaterialDataId get_height_map_id();
EMaterialDataId get_splat_map_id();
EMaterialDataId get_static_base_color_id();
EMaterialDataId get_static_metal_id();
EMaterialDataId get_static_normal_id();
EMaterialDataId get_splat_base_color_id();
EMaterialDataId get_splat_normal_id();
EMaterialDataId get_splat_metallic_id();
EMaterialDataId get_render_static_geometry_id();

} // namespace NMaterialTerrain
