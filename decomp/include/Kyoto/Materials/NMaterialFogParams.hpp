#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialFogParams {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_fog_params_offset_data_id();
rstl::single_ptr< CMaterialInstanceData > build_fog_params_unknown_instance();
rstl::single_ptr< CMaterialInstanceData > build_fog_params_fog_volume_instance(EFogParamsShaderMode mode);
rstl::single_ptr< CMaterialInstanceData > build_fog_params_water_volume_instance(float amount);

} // namespace NMaterialFogParams
