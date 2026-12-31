#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialColorAccessibility {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_source_texture_id();
EMaterialDataId get_color_lut_texture_id();
EMaterialDataId get_color_lut_params_id();
rstl::single_ptr< CMaterialInstanceData >
build_apply_color_lut_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& source,
                               const TCachedToken< CGraphicsTextureToken >& lut);

} // namespace NMaterialColorAccessibility
