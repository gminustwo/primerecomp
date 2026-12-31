#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialUberPostMP1 {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_bloom_texture_id();
EMaterialDataId get_framebuffer_texture_id();
EMaterialFlag get_additive_damage_signal_flag();
EMaterialDataId get_radial_damage_tint_color_id();

} // namespace NMaterialUberPostMP1
