#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialDecalCommon {

EMaterialDataId get_depth_texture_id();
EMaterialDataId get_albedo_texture_id();
EMaterialDataId get_normal_texture_id();
EMaterialDataId get_spec_texture_id();
EMaterialDataId get_gbuffer_texture_id();
EMaterialDataId get_gbuffer_flags_texture_id();
EMaterialDataId get_material_transform_id();
EMaterialDataId get_view_to_decal_transform_id();
EMaterialDataId get_decal_params_id();
rstl::single_ptr< CMaterialInstanceData > build_common_mtrl();

} // namespace NMaterialDecalCommon
