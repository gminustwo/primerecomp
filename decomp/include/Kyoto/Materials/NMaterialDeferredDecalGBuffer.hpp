#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialDeferredDecalGBuffer {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_mode_id();
EMaterialDataId get_gbuffer_texture_id();
EMaterialDataId get_normalspec_texture_id();
EMaterialDataId get_lightscale_texture_id();
rstl::single_ptr< CMaterialInstanceData > build();

} // namespace NMaterialDeferredDecalGBuffer
