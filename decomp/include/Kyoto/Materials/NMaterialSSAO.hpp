#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureSampler;
class CGraphicsTextureToken;
class CVector4f;

namespace NMaterialSSAO {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_ssao_gbuffer_id();
EMaterialDataId get_ssao_depth_id();
EMaterialDataId get_ssao_ao_id();
EMaterialDataId get_ssao_flags_id();
EMaterialDataId get_ssao_noise_id();
EMaterialDataId get_ssao_params0_id();
EMaterialDataId get_ssao_params1_id();
EMaterialDataId get_ssao_params2_id();
rstl::single_ptr< CMaterialInstanceData >
build_depth_to_camera_z_instance(const CVector4f& params,
                                 const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                 const rstl::rc_ptr< CGraphicsTextureSampler >& sampler);
rstl::single_ptr< CMaterialInstanceData >
build_camera_z_downsample_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                   const rstl::rc_ptr< CGraphicsTextureSampler >& sampler);
rstl::single_ptr< CMaterialInstanceData >
build_depth_to_camera_z_with_downsample_instance(const CVector4f& params,
                                                 const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                 const rstl::rc_ptr< CGraphicsTextureSampler >& sampler);
rstl::single_ptr< CMaterialInstanceData >
build_scalable_ambient_obscurance_instance(const CVector4f& params, const CVector4f& params2,
                                           const CVector4f& params3,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                           const rstl::rc_ptr< CGraphicsTextureSampler >& sampler,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                                           const rstl::rc_ptr< CGraphicsTextureSampler >& sampler2,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture3,
                                           const rstl::rc_ptr< CGraphicsTextureSampler >& sampler3);
rstl::single_ptr< CMaterialInstanceData >
build_apply_ao_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                        const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2);

} // namespace NMaterialSSAO
