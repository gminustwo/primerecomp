#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialTextureReduce {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_texture_id();

} // namespace NMaterialTextureReduce
