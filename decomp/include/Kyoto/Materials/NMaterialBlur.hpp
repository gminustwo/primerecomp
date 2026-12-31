#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

namespace NMaterialBlur {

// The names are guesses: across and down; 3, 5 and 9 pixels.
enum EBlurPass : int;
enum EBlurKernelSize : int;
enum EBlurKernelWeight : int;

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_blur_texture_data_id();
EMaterialDataId get_blur_sample_param_data_id(uint index);
rstl::single_ptr< CMaterialInstanceData >
build_blur_instance_impl(EBlurShaderMode mode, EBlurPass pass, EBlurKernelSize size, EBlurKernelWeight weight,
                         const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_blur_instance(EBlurPass pass, EBlurKernelSize size, EBlurKernelWeight weight,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

} // namespace NMaterialBlur
