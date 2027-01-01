#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialAmbientBasePass {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_ambient_source_data_id();
EMaterialDataId get_gbuffer_mtrl_data_id();
rstl::auto_ptr< CMaterialInstanceData >
build_partial_instance_data(const rstl::ncrc_ptr< CGraphicsTextureToken >& gbuffer);

} // namespace NMaterialAmbientBasePass
