#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialLightShafts {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_texture_data_id();
EMaterialDataId get_sample_param_data_id();
EMaterialDataId get_color_modulate_data_id();

} // namespace NMaterialLightShafts
