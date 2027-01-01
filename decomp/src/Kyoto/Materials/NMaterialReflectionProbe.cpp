#include "Kyoto/Materials/NMaterialReflectionProbe.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CReflectionProbeBlendMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

namespace NMaterialReflectionProbe {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xe6aba1aa, 0xc786, 0x49e8, 0x84, 0x13, 0x63, 0xe7, 0x3a, 0x71, 0xc2, 0x1c);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_params_data_id() { return kMDI_CCH0; }
EMaterialDataId get_source_texture_0_data_id() { return kMDI_TCH0; }
EMaterialDataId get_source_texture_1_data_id() { return kMDI_TCH1; }
EMaterialDataId get_source_texture_2_data_id() { return kMDI_TCH2; }
EMaterialDataId get_source_texture_3_data_id() { return kMDI_TCH3; }
EMaterialDataId get_convolution_sample_params_data_id() { return kMDI_ECH0; }
EMaterialDataId get_convolution_view_matrix_data_id() { return kMDI_MCH0; }

float calc_solid_angle_per_texel(uint width, uint height) {
  // a sixth of the sphere
  return 2.0943952f * FastReciprocalF(float(width)) * FastReciprocalF(float(height));
}

CVector4i build_convolution_sample_params(uint sampleCount) { return CVector4i(sampleCount, 0, 0, 0); }

CVector4f build_convolution_ggx_params(float x, float w) { return CVector4f(x, 0.0f, 0.0f, w); }

rstl::single_ptr< CMaterialInstanceData >
build_convolution_ggx_instance(const CVector4i& params, const CVector4f& params2, const CMatrix4f& value,
                               const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kRPSM_ConvolutionGGX)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params2))
      .AddInt4(kMDI_ECH0, params)
      .AddMatrix4(kMDI_MCH0, value)
      .AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

CVector4f build_cube_map_to_equirectangular_params(float x, float z, float w) {
  return CVector4f(x, 0.0f, z, w);
}

rstl::single_ptr< CMaterialInstanceData >
build_cube_map_to_equirectangular_instance(const CVector4f& params,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kRPSM_CubeMapToEquirectangular)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

CReflectionProbeBlendMaterialInstanceData
make_linear_blend_instance(const CVector2f& weights, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture0,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture1) {
  return CReflectionProbeBlendMaterialInstanceData(
      get_function_desc().mTypeId, TMaterialFlags(), CMaterialIntData(kMDI_SHID, kRPSM_LinearBlend2),
      CMaterialColorData(kMDI_CCH0, CColor4f(weights.GetX(), weights.GetY(), 0.f, 0.f)),
      CMaterialTextureRawData(kMDI_TCH0, texture0),
      CMaterialTextureRawData(kMDI_TCH1, texture1));
}

CReflectionProbeBlendMaterialInstanceData
make_linear_blend_instance(const CVector3f& weights, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture0,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture1,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2) {
  return CReflectionProbeBlendMaterialInstanceData(
      get_function_desc().mTypeId, TMaterialFlags(), CMaterialIntData(kMDI_SHID, kRPSM_LinearBlend3),
      CMaterialColorData(kMDI_CCH0, CColor4f(weights.GetX(), weights.GetY(), weights.GetZ(), 0.f)),
      CMaterialTextureRawData(kMDI_TCH0, texture0),
      CMaterialTextureRawData(kMDI_TCH1, texture1),
      CMaterialTextureRawData(kMDI_TCH2, texture2));
}

CReflectionProbeBlendMaterialInstanceData
make_linear_blend_instance(const CVector4f& weights, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture0,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture1,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture3) {
  return CReflectionProbeBlendMaterialInstanceData(
      get_function_desc().mTypeId, TMaterialFlags(), CMaterialIntData(kMDI_SHID, kRPSM_LinearBlend4),
      CMaterialColorData(kMDI_CCH0, CColor4f(weights.GetX(), weights.GetY(), weights.GetZ(), weights.GetW())),
      CMaterialTextureRawData(kMDI_TCH0, texture0),
      CMaterialTextureRawData(kMDI_TCH1, texture1),
      CMaterialTextureRawData(kMDI_TCH2, texture2),
      CMaterialTextureRawData(kMDI_TCH3, texture3));
}

CVector4f build_debug_view_params(float x, float y, EDebugNormal normal) {
  return CVector4f(x, y, int(normal) == 0 ? 0.0f : int(normal) == 1 ? 1.0f : 0.0f, 0.0f);
}

rstl::single_ptr< CMaterialInstanceData >
build_debug_view_instance(const CVector4f& params, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kRPSM_DebugView)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddTextureRaw(kMDI_REFL, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_debug_view_instance(const CVector4f& params, const TCachedToken< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kRPSM_DebugView)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddTextureToken(kMDI_REFL, texture, STextureUsageInfo());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialReflectionProbe
