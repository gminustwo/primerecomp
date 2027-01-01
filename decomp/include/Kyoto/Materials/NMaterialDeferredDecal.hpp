#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialDeferredDecal {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_albedo_color_id();
EMaterialDataId get_instance_data_id();
EMaterialDataId get_draw_call_params_id();
rstl::single_ptr< CMaterialInstanceData >
build_instance_textures_mtrl(const TCachedToken< CGraphicsTextureToken >& albedo,
                             const TCachedToken< CGraphicsTextureToken >& normal);

} // namespace NMaterialDeferredDecal
