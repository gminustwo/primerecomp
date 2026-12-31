#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialDataView_Model {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_scalar_view_data_id();
EMaterialDataId get_color_view_data_id();
EMaterialDataId get_texture_view_data_id();
EMaterialDataId get_texture_layered_data_id();
EMaterialDataId get_texel_density_texture_data_id();
EMaterialDataId get_texture_view_mode_data_id();
EMaterialDataId get_output_mode_data_id();

} // namespace NMaterialDataView_Model
