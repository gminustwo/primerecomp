#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "types.h"

namespace NMaterialDamageTint {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_mode_id();
EMaterialDataId get_params_id();

} // namespace NMaterialDamageTint
