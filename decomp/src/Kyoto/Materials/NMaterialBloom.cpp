#include "Kyoto/Materials/NMaterialBloom.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

namespace NMaterialBloom {

static const CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xdd2d1495, 0x97e0, 0x4581, 0xa3, 0x8b, 0x94, 0x11, 0xd8, 0x17, 0x45, 0x1b);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_bloom_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_bloom_texture2_data_id() { return kMDI_TCH1; }
EMaterialDataId get_bloom_texture_size_params_data_id() { return kMDI_CCH0; }
EMaterialDataId get_bloom_bright_pass_params_data_id() { return kMDI_CCH1; }
EMaterialDataId get_bloom_color_mod_data_id() { return kMDI_CCH2; }

CVector4f build_bloom_bright_pass_params(float threshold, float scale) {
  return CVector4f(threshold, scale, 0.0f, 0.0f);
}

// The size of a pixel and half of it.
CVector4f build_bloom_texture_size_params(uint width, uint height) {
  const float x = width != 0 ? FastReciprocalF(float(width)) : 0.0f;
  const float y = height != 0 ? FastReciprocalF(float(height)) : 0.0f;
  return CVector4f(x, y, x * 0.5f, y * 0.5f);
}

rstl::single_ptr< CMaterialInstanceData >
build_bloom_bright_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                 const CVector4f& params) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kBSM_BrightPass);
  builder.AddTextureRaw(kMDI_TCH0, texture).AddColor(kMDI_CCH1, CColor4f::FromVector4f(params));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_16_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                  const CVector4f& params) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kBSM_ReduceBy16);
  builder.AddTextureRaw(kMDI_TCH0, texture).AddColor(kMDI_CCH0, CColor4f::FromVector4f(params));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_16_and_bright_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                  const CVector4f& params, const CVector4f& params2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kBSM_ReduceBy16AndBrightPass);
  builder.AddTextureRaw(kMDI_TCH0, texture)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH1, CColor4f::FromVector4f(params2))
      .AddColor(kMDI_CCH2, skWhite);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_4_blur_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                      const CVector4f& params) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kBSM_ReduceBy4Blur);
  builder.AddTextureRaw(kMDI_TCH0, texture).AddColor(kMDI_CCH0, CColor4f::FromVector4f(params));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_bloom_reduce_by_4_blur_and_bright_pass_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                      const CVector4f& params, const CVector4f& params2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kBSM_ReduceBy4BlurAndBrightPass);
  builder.AddTextureRaw(kMDI_TCH0, texture)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH1, CColor4f::FromVector4f(params2));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_bloom_upscale_by_4_blur_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                       const CVector4f& params) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kBSM_UpscaleBy4Blur);
  builder.AddTextureRaw(kMDI_TCH0, texture)
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH2, skWhite);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_bloom_apply_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kBSM_Apply);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialBloom
