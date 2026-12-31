#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialEnvFX {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_fx_mode_id();
EMaterialDataId get_gradient_texture_id();
EMaterialDataId get_flake_texture_id();
EMaterialDataId get_params_id();
EMaterialDataId get_grid_cell_data_id();

} // namespace NMaterialEnvFX
