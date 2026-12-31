#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialWaterSurfaceDynamics {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_shader_mode_id();
EMaterialDataId get_current_state_texture_id0();
EMaterialDataId get_current_state_texture_id1();
EMaterialDataId get_current_state_texture_id2();
EMaterialDataId get_flow_boundary_texture_id();
EMaterialDataId get_params_id();

} // namespace NMaterialWaterSurfaceDynamics
