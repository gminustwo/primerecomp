#include "Kyoto/Materials/NMaterialBlur.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/reserved_vector.hpp"

namespace NMaterialBlur {

// Where the pixels that are added are, and how much each counts.
static rstl::reserved_vector< CVector4f, 6 > BuildSamples(EBlurPass pass, EBlurKernelSize size,
                                                          EBlurKernelWeight weight) {
  const float x = pass == EBlurPass(0) ? 1.0f : 0.0f;
  const float y = pass == EBlurPass(1) ? 1.0f : 0.0f;
  rstl::reserved_vector< CVector4f, 6 > samples;
  if (weight == EBlurKernelWeight(0)) {
    switch (int(size)) {
    case 0:
      samples.push_back(CVector4f(x * 0.0f, y * 0.0f, 0.0f, 0.5f));
      samples.push_back(CVector4f(x, y, 0.0f, 0.25f));
      break;
    case 1:
      samples.push_back(CVector4f(x * 0.0f, y * 0.0f, 0.0f, 0.375f));
      samples.push_back(CVector4f(x, y, 0.0f, 0.25f));
      samples.push_back(CVector4f(x * 2.0f, y * 2.0f, 0.0f, 0.0625f));
      break;
    case 2:
      samples.push_back(CVector4f(x * 0.0f, y * 0.0f, 0.0f, 0.2734375f));
      samples.push_back(CVector4f(x, y, 0.0f, 0.21875f));
      samples.push_back(CVector4f(x * 2.0f, y * 2.0f, 0.0f, 0.109375f));
      samples.push_back(CVector4f(x * 3.0f, y * 3.0f, 0.0f, 0.03125f));
      samples.push_back(CVector4f(x * 4.0f, y * 4.0f, 0.0f, 0.00390625f));
      break;
    }
  }
  return samples;
}

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xe1ea5f9e, 0x6bfb, 0x4d5f, 0x9f, 0xb4, 0x01, 0x91, 0x3e, 0x04, 0xfa, 0xa9);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_blur_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_blur_sample_param_data_id(uint index) {
  return index < 6 ? EMaterialDataId(kMDI_CCH0 + index) : EMaterialDataId(-1);
}

rstl::single_ptr< CMaterialInstanceData >
build_blur_instance_impl(EBlurShaderMode mode, EBlurPass pass, EBlurKernelSize size, EBlurKernelWeight weight,
                         const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  const rstl::reserved_vector< CVector4f, 6 > samples = BuildSamples(pass, size, weight);
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, mode);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  for (uint i = 0; i < samples.size(); ++i) {
    builder.AddColor(get_blur_sample_param_data_id(i), CColor4f::FromVector4f(samples[i]));
  }
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_blur_instance(EBlurPass pass, EBlurKernelSize size, EBlurKernelWeight weight,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  EBlurShaderMode mode = kBSM_Blur3;
  if (int(size) == 1) {
    mode = kBSM_Blur5;
  } else if (int(size) == 2) {
    mode = kBSM_Blur9;
  }
  return build_blur_instance_impl(mode, pass, size, weight, texture);
}

} // namespace NMaterialBlur
