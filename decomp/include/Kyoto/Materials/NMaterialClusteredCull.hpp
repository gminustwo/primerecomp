#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CVector3i;

namespace NMaterialClusteredCull {

const SMaterialFunctionDesc& get_function_desc();
CVector3i get_dispatch_local_size();
EMaterialDataId get_cull_material_data_id();
rstl::single_ptr< CMaterialInstanceData > build_raster_instance();

} // namespace NMaterialClusteredCull
