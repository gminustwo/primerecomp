#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialLavaSurface {

CGuid get_mtrl_typeId();
EMaterialDataId get_color_map_id();
EMaterialDataId get_flow_map_id();
EMaterialDataId get_source_flow_map_id();
EMaterialDataId get_noise_map_id();
EMaterialDataId get_height_map_id();
EMaterialDataId get_params0_id();
EMaterialDataId get_params1_id();
EMaterialDataId get_surface_params_id();

} // namespace NMaterialLavaSurface
