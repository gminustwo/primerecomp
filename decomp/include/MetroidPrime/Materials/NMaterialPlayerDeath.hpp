#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "types.h"

namespace NMaterialPlayerDeath {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_params0_id();
EMaterialDataId get_params1_id();

} // namespace NMaterialPlayerDeath
