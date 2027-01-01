#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CToken;

namespace NMaterialHeightfield {

const SMaterialFunctionDesc& get_function_desc();
rstl::single_ptr< CMaterialInstanceData > build_material_instance(const CToken& texture);
EMaterialDataId get_heightmap_id();
EMaterialDataId get_uniform_data_id();

} // namespace NMaterialHeightfield
