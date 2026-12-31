#pragma once

#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"

namespace NMaterialVariableRateShading {
// What is copied, from which picture to which. The names are guesses.
enum EMode { kM_ToQuarter, kM_ToFull, kM_DepthToFull, kM_ColorToQuarter };

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId color_texture_id();
EMaterialDataId depth_texture_id();

} // namespace NMaterialVariableRateShading
