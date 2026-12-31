#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialSpriteList {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_texture_sample_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const TCachedToken< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_untransformed_instance(const TCachedToken< CGraphicsTextureToken >& texture);

} // namespace NMaterialSpriteList
