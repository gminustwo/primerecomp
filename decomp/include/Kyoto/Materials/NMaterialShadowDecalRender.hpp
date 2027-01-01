#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialShadowDecalRender {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_mode_id();
EMaterialDataId get_geometry_params_id();
EMaterialDataId get_screenspace_params_id();
EMaterialDataId get_decal_texture_id();
EMaterialDataId get_screen_depth_texture_id();
EMaterialFlag get_use_geometry_flag();

} // namespace NMaterialShadowDecalRender
