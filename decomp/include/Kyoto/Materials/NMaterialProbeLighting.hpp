#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialProbeLighting {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_probe_lighting_probe_data_id();
rstl::single_ptr< CMaterialInstanceData > build_probe_lighting_instance(EProbeLightingShaderMode mode);

} // namespace NMaterialProbeLighting
