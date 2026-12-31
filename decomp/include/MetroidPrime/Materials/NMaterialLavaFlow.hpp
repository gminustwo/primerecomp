#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialLavaFlow {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_params0_id();
EMaterialDataId get_params1_id();
EMaterialDataId get_params2_id();
EMaterialDataId get_pattern_map_id();
EMaterialDataId get_flow_map_id();
EMaterialDataId get_gradient_map_id();
EMaterialDataId get_temperature_map_id();

} // namespace NMaterialLavaFlow
