#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CReflectionProbeBlendMaterialInstanceData;
class CVector2f;
class CVector3f;
class CVector4f;
class CVector4i;

namespace NMaterialReflectionProbe {

enum EDebugNormal : int;

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_params_data_id();
EMaterialDataId get_source_texture_0_data_id();
EMaterialDataId get_source_texture_1_data_id();
EMaterialDataId get_source_texture_2_data_id();
EMaterialDataId get_source_texture_3_data_id();
EMaterialDataId get_convolution_sample_params_data_id();
EMaterialDataId get_convolution_view_matrix_data_id();
float calc_solid_angle_per_texel(uint width, uint height);
CVector4i build_convolution_sample_params(uint sampleCount);
CVector4f build_convolution_ggx_params(float x, float w);
rstl::single_ptr< CMaterialInstanceData >
build_convolution_ggx_instance(const CVector4i& params, const CVector4f& params2, const CMatrix4f& value,
                               const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
CVector4f build_cube_map_to_equirectangular_params(float x, float z, float w);
rstl::single_ptr< CMaterialInstanceData >
build_cube_map_to_equirectangular_instance(const CVector4f& params,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
// Mix two to four probes; the first parameter says how much of each.
CReflectionProbeBlendMaterialInstanceData
make_linear_blend_instance(const CVector2f& weights, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture0,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture1);
CReflectionProbeBlendMaterialInstanceData
make_linear_blend_instance(const CVector3f& weights, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture0,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture1,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2);
CReflectionProbeBlendMaterialInstanceData
make_linear_blend_instance(const CVector4f& weights, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture0,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture1,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture3);
CVector4f build_debug_view_params(float x, float y, EDebugNormal normal);
rstl::single_ptr< CMaterialInstanceData >
build_debug_view_instance(const CVector4f& params, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_debug_view_instance(const CVector4f& params, const TCachedToken< CGraphicsTextureToken >& texture);

} // namespace NMaterialReflectionProbe
