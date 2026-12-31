#include "Kyoto/Materials/NMaterialSSAO.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialSSAO {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x78f31c74, 0x8705, 0x4914, 0xa9, 0x6c, 0xb9, 0x08, 0x65, 0x7f, 0xad, 0xfa);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_ssao_gbuffer_id() { return kMDI_TCH0; }
EMaterialDataId get_ssao_depth_id() { return kMDI_ZBUF; }
EMaterialDataId get_ssao_ao_id() { return kMDI_TCH1; }
EMaterialDataId get_ssao_flags_id() { return kMDI_TCH2; }
EMaterialDataId get_ssao_noise_id() { return kMDI_TCH3; }
EMaterialDataId get_ssao_params0_id() { return kMDI_CCH0; }
EMaterialDataId get_ssao_params1_id() { return kMDI_CCH1; }
EMaterialDataId get_ssao_params2_id() { return kMDI_CCH2; }

rstl::single_ptr< CMaterialInstanceData >
build_depth_to_camera_z_instance(const CVector4f& params,
                                 const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                 const rstl::rc_ptr< CGraphicsTextureSampler >& sampler) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSSAOSM_DepthToCameraZ);
  builder.AddColor(kMDI_CCH0, CColor4f::FromVector4f(params)).AddTextureRaw(kMDI_ZBUF, texture, sampler, 0);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_camera_z_downsample_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                   const rstl::rc_ptr< CGraphicsTextureSampler >& sampler) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSSAOSM_CameraZDownsample);
  builder.AddTextureRaw(kMDI_ZBUF, texture, sampler, 0);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_depth_to_camera_z_with_downsample_instance(const CVector4f& params,
                                                 const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                 const rstl::rc_ptr< CGraphicsTextureSampler >& sampler) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSSAOSM_DepthToCameraZWithDownsample);
  builder.AddColor(kMDI_CCH0, CColor4f::FromVector4f(params)).AddTextureRaw(kMDI_ZBUF, texture, sampler, 0);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_scalable_ambient_obscurance_instance(const CVector4f& params, const CVector4f& params2,
                                           const CVector4f& params3,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                           const rstl::rc_ptr< CGraphicsTextureSampler >& sampler,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                                           const rstl::rc_ptr< CGraphicsTextureSampler >& sampler2,
                                           const rstl::ncrc_ptr< CGraphicsTextureToken >& texture3,
                                           const rstl::rc_ptr< CGraphicsTextureSampler >& sampler3) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSSAOSM_ScalableAmbientObscurance);
  builder.AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH1, CColor4f::FromVector4f(params2))
      .AddColor(kMDI_CCH2, CColor4f::FromVector4f(params3))
      .AddTextureRaw(kMDI_TCH0, texture, sampler, 0)
      .AddTextureRaw(kMDI_ZBUF, texture2, sampler2, 0)
      .AddTextureRaw(kMDI_TCH3, texture3, sampler3, 0);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_apply_ao_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                        const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSSAOSM_ApplyAo);
  builder.AddTextureRaw(kMDI_TCH1, texture).AddTextureRaw(kMDI_TCH2, texture2);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialSSAO
