#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CVector4f;

namespace NMaterialBloom {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_bloom_texture_data_id();
EMaterialDataId get_bloom_texture2_data_id();
EMaterialDataId get_bloom_texture_size_params_data_id();
EMaterialDataId get_bloom_bright_pass_params_data_id();
EMaterialDataId get_bloom_color_mod_data_id();
CVector4f build_bloom_bright_pass_params(float threshold, float scale);
// The size of a pixel and half of it.
CVector4f build_bloom_texture_size_params(uint width, uint height);
rstl::single_ptr< CMaterialInstanceData >
build_bloom_bright_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                 const CVector4f& params);
rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_16_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                  const CVector4f& params);
rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_16_and_bright_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                  const CVector4f& params, const CVector4f& params2);
rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_4_blur_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                      const CVector4f& params);
rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_4_blur_and_bright_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                      const CVector4f& params, const CVector4f& params2);
rstl::single_ptr< CMaterialInstanceData >
build_bloom_upscale_by_4_blur_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                       const CVector4f& params);
rstl::single_ptr< CMaterialInstanceData >
build_bloom_apply_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

} // namespace NMaterialBloom
