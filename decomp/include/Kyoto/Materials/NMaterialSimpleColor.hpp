#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;

namespace NMaterialSimpleColor {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_color_sample_data_id();
rstl::single_ptr< CMaterialInstanceData > build_color_sample_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_highlight_color_sample_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_color_sample_untransformed_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_vertex_color_sample_instance();
rstl::single_ptr< CMaterialInstanceData > build_vertex_color_sample_output_luminance_instance();
rstl::single_ptr< CMaterialInstanceData > build_vertex_color_uniform_color_instance(const CColor4f& color);

} // namespace NMaterialSimpleColor
