#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAABox2i;
class CColor4f;
class CGraphicsTextureToken;

namespace NMaterialClearRect {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_clear_rect_bounds_data_id();
EMaterialDataId get_clear_depth_data_id();
EMaterialDataId get_clear_color_data_id(uchar index);
EMaterialDataId get_depth_texture_values_data_id();
rstl::single_ptr< CMaterialInstanceData > build_clear_rect_instance(const CAABox2i& rect, float depth,
                                                                    const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_clear_rect_instance(const CColor4f& color,
                                                                    const CColor4f& color2);
rstl::single_ptr< CMaterialInstanceData >
build_copy_depth_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_copy_depth_flip_y_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

} // namespace NMaterialClearRect
