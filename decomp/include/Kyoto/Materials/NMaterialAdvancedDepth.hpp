#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialAdvancedDepth {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_cascaded_depth_data_id();
rstl::single_ptr< CMaterialInstanceData > build_instance();

} // namespace NMaterialAdvancedDepth
