#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;

namespace NMaterialBlurFilter {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_screen_texture_id();
EMaterialDataId get_params0_id();
CColor4f build_params0(float x, float y);

} // namespace NMaterialBlurFilter
