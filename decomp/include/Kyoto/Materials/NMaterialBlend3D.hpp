#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialBlend3D {

// How much of each texture, and the size. The names of the fields are guesses.
struct SBlendParams {
  CVector4f mWeights;
  CVector4i mSize;
};
CHECK_SIZEOF(SBlendParams, 0x20);

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_output_texture_data_id();
EMaterialDataId get_input_texture_0_data_id();
EMaterialDataId get_input_texture_1_data_id();
EMaterialDataId get_input_texture_2_data_id();
EMaterialDataId get_input_texture_3_data_id();
EMaterialDataId get_blend_params_data_id();

} // namespace NMaterialBlend3D
