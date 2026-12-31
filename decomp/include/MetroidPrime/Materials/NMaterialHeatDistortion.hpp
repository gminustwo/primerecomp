#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialHeatDistortion {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_mode_id();
EMaterialDataId get_screen_texture_id();
EMaterialDataId get_indirect_texture_id();
EMaterialDataId get_params_id();

} // namespace NMaterialHeatDistortion
