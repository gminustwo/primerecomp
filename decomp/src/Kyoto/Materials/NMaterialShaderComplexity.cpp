#include "Kyoto/Materials/NMaterialShaderComplexity.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CMath.hpp"

namespace NMaterialShaderComplexity {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x92dcaffa, 0xb156, 0x453a, 0x8b, 0x01, 0x48, 0x73, 0x3c, 0x87, 0xdd, 0x05);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_params_id() { return kMDI_CCH0; }
EMaterialDataId get_complexity_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_remap_texture_id() { return kMDI_TCH1; }

// The rows of colors, from few instructions to many.
static inline rstl::ncrc_ptr< CGraphicsTextureToken > build_colors(ELUT colors) {
  static const uint skColors[9][kLUT_Count] = {
      {0xff20ff00, 0xff818704, 0xff191919}, {0xff00ff00, 0xfffff109, 0xff333333}, {0xff00840c, 0xffff1d12, 0xff4c4c4c},
      {0xff003737, 0xff260234, 0xff666666}, {0xff000c84, 0xff000093, 0xff7f7f7f}, {0xff0000b2, 0xff452cff, 0xff999999},
      {0xff0000ff, 0xff0000fb, 0xffb2b2b2}, {0xff8000ff, 0xffb078fe, 0xffcccccc}, {0xffe5e5ff, 0xffffffff, 0xffe5e5e5},
  };
  SBuildTextureParams params(kTT_2D, kTFmt_Rgba8Srgb, EMultiSample(0), 10, 1, 1, 1, 1, 0,
                             SBuildTextureSamplerParams::Simple(ETextureFilter(1), kTW_Wrap,
                                                                SBuildTextureSamplerParams::skDefaultBorder));
  params.mMips.resize(1, STextureMip());
  params.mMips[0].mSize = 10 * sizeof(uint);
  params.mMips[0].mData = rstl::auto_ptr< uchar >(static_cast< uchar* >(CMemory::Alloc(
      params.mMips[0].mSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8_t")));
  if (uint(colors) >= uint(kLUT_Count)) {
    return rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
  uint* const pixels = reinterpret_cast< uint* >(params.mMips[0].mData.get());
  pixels[0] = 0xff000000;
  for (int i = 0; i < 9; ++i) {
    pixels[i + 1] = skColors[i][colors];
  }
  return CGraphicsUtil::BuildTexture(params);
}

rstl::single_ptr< CMaterialInstanceData > build_instance(ELUT colors) {
  static constexpr CColor4f skParams(0.f, 0.f, 0.f, 1.f);
  CMaterialInstanceDataBuilder builder;
  builder.AddColor(get_params_id(), skParams)
      .AddTextureRaw(get_complexity_texture_id(), rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddTextureRaw(get_remap_texture_id(), build_colors(colors));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

// Where a number is between the least and the most; more than 1 above that.
static inline float get_share(int value, float least, float most) {
  return CMath::NeonMax((float(value) - least) / CMath::NeonMax(most - least, 0.001f), 0.f);
}

float compute_complexity(EType type, int unused, int instructions, int textureReads) {
  float instructionWeight, textureWeight;
  float leastInstructions, mostInstructions, leastReads, mostReads;
  switch (type) {
  case kT_Game:
    instructionWeight = 0.75f;
    textureWeight = 0.25f;
    leastInstructions = float(NRenderDebugDefaults::skShaderComplexity_NVN_InstructionMin);
    mostInstructions = float(NRenderDebugDefaults::skShaderComplexity_NVN_InstructionMax);
    leastReads = float(NRenderDebugDefaults::skShaderComplexity_NVN_TexMin);
    mostReads = float(NRenderDebugDefaults::skShaderComplexity_NVN_TexMax);
    break;
  case kT_Fixed:
    instructionWeight = 0.5f;
    textureWeight = 0.5f;
    leastInstructions = 26.f;
    mostInstructions = 231.f;
    leastReads = -0.45f;
    mostReads = 8.f;
    break;
  default:
    return 0.f;
  }
  const float unusedWeight = 0.f;
  const float scale = 1.f / CMath::NeonMax(unusedWeight + instructionWeight + textureWeight, 0.001f);
  return CMath::NeonMax(float(unused), 0.f) * (scale * unusedWeight) +
         get_share(instructions, leastInstructions, mostInstructions) * (instructionWeight * scale) +
         get_share(textureReads, leastReads, mostReads) * (textureWeight * scale);
}

void render_complexity_remap(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                             CMaterialInstanceData& material, const rstl::ncrc_ptr< CGraphicsTextureToken >& complexity) {
  material.BindColorData(get_params_id(), CColor4f(0.f, 1.f, 2.f, 7.f / 9.f));
  material.BindTextureData(get_complexity_texture_id(), complexity);
  CRender2D::SetupTransforms(context.TransformCache());
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawFullTarget_Untransformed(context, target, material);
  material.BindTextureData(get_complexity_texture_id(), rstl::ncrc_ptr< CGraphicsTextureToken >());
}

} // namespace NMaterialShaderComplexity
