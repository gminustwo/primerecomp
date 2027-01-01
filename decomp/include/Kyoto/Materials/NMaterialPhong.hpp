#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialPhong {

const SMaterialFunctionDesc& get_function_desc();
bool is_phong_material(const CGuid& type);

} // namespace NMaterialPhong
