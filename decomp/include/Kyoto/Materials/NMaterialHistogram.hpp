#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CVector4f;

namespace NMaterialHistogram {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_histogram_texture_id();
EMaterialDataId get_histogram_range_id();
EMaterialDataId get_histogram_value_scale_id();
rstl::single_ptr< CMaterialInstanceData >
build_histogram_instance(const CVector4f& params, const CVector4f& params2,
                         const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_luminance_histogram_instance(const CVector4f& params,
                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

} // namespace NMaterialHistogram
