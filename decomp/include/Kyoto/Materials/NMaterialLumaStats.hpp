#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialLumaStats {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_luma_stats_texture_data_id();
EMaterialDataId get_luma_stats_params0_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_luma_stats_calc_luma_copy_rgb_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_luma_stats_calc_mean_variance_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_luma_stats_reduce_mean_variance_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

} // namespace NMaterialLumaStats
