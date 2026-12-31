#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialSimpleDepth {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_texture_sample_data_id();
rstl::single_ptr< CMaterialInstanceData > build_depth_only_instance();
rstl::single_ptr< CMaterialInstanceData >
build_depth_only_texture_alpha_test_instance(const TCachedToken< CGraphicsTextureToken >& texture);

} // namespace NMaterialSimpleDepth
