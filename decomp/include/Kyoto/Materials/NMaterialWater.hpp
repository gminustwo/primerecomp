#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialWater {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_feature_flags_id();
EMaterialDataId get_projected_lightmap_params_id();
EMaterialDataId get_surface_params_id();
EMaterialDataId get_wave_params_id();
EMaterialDataId get_rain_drop_params_id();
EMaterialDataId get_normal_map_id();
EMaterialDataId get_reflection_map_id();
EMaterialDataId get_flow_map_id();
EMaterialDataId get_source_flow_map_id();
EMaterialDataId get_projected_lightmap_id();
EMaterialDataId get_rain_drop_ripple_noise_id();

} // namespace NMaterialWater
