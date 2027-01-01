#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;
class CGraphicsTextureToken;
class CMaterialTextureData;
class CVector4f;
struct STextureUsageInfo;

namespace NMaterialSimpleTexture {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_texture_sample_data_id();
EMaterialDataId get_texcoord_anim_data_id();
EMaterialDataId get_color_sample_data_id();
EMaterialDataId get_mip_level_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const TCachedToken< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_untransformed_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_opaque_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                        const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                        const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                        const CColor4f& color, const STextureUsageInfo& usage);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_uniform_alpha_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                      const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_untransformed_instance(rstl::single_ptr< CMaterialTextureData >&& texture,
                                                      const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_untransformed_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                      const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_single_channel_texture_sample_mod_color_untransformed_instance(
    rstl::single_ptr< CMaterialTextureData >&& texture, const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_mod_color_alpha_tested_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                                     const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_output_srgb_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_transform_texture_sample_mod_color_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                  const CVector4f& params, const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_transform_texture_sample_mod_color_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                                  const CVector4f& params, const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_transform_texture_sample_mod_color_mip_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                                      const CVector4f& params, const CColor4f& color);

} // namespace NMaterialSimpleTexture
