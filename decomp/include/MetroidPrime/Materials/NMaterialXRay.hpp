#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialXRay {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_screen_texture_id();
EMaterialDataId get_params0_id();
EMaterialDataId get_params1_id();
EMaterialDataId get_params2_id();
EMaterialDataId get_params3_id();
EMaterialDataId get_params4_id();
EMaterialDataId get_params5_id();
EMaterialDataId get_params6_id();
EMaterialDataId get_params7_id();

} // namespace NMaterialXRay
