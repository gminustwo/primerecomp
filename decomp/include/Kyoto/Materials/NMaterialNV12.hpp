#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialNV12 {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_nv12_L_texture_data_id();
EMaterialDataId get_nv12_UV_texture_data_id();
EMaterialDataId get_nv12_color_transform_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_nv12_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2, const CMatrix4f& value);

} // namespace NMaterialNV12
