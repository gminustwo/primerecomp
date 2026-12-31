#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialLightPrePass {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_gbuffer_material_data_id();
EMaterialDataId get_depth_map_material_data_id();
EMaterialDataId get_enable_luma2_attn_data_id();
EMaterialDataId get_light_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_light_pre_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& gbuffer,
                              const rstl::ncrc_ptr< CGraphicsTextureToken >& depth);

} // namespace NMaterialLightPrePass
