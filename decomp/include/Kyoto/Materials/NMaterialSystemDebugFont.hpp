#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialSystemDebugFont {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_font_texture_id();

} // namespace NMaterialSystemDebugFont
