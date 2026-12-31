#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialPhysicallyBased {

const SMaterialFunctionDesc& get_function_desc();
bool is_physically_based_material(const CGuid& type);

} // namespace NMaterialPhysicallyBased
