#pragma once

#include "Kyoto/Graphics/CColorGradeData.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CRenderPass_Bloom.hpp"
#include "Kyoto/Graphics/CRenderPass_ChromaticAberration.hpp"
#include "Kyoto/Graphics/CRenderPass_Tonemap.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
struct SHeatDistortionData;
struct SScissorTestState;
struct STonemapParams;

// What is done to a picture; what is null isn't. The names of the fields are guesses.
struct SPostFXData {
  const SHeatDistortionData* mHeatDistortion;
  const SBloomData* mBloom;
  const SBloomCompositeCallback* mBloomComposite;
  const STonemapParams* mTonemap;
  const SChromaticAberrationParams* mChromaticAberration;
  CColorGradeData mColorGrade;
};
CHECK_SIZEOF(SPostFXData, 0x70);

// The effects on the finished picture, one after the other. The names of the fields are guesses.
class CRenderPass_PostFX {
public:
  CRenderPass_PostFX();

  // The two can be the same.
  void Render(CGraphicsDeviceContext& context, const SPostFXData& data, const SScissorTestState& scissor,
              const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& source,
              const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target);

private:
  void RenderScreenSpaceHeatDistortion(CGraphicsDeviceContext& context,
                                       const rstl::ncrc_ptr< CGraphicsTextureToken >& source,
                                       CGraphicsFrameBufferToken& target, const SHeatDistortionData& data);
  void SetupSpareLDRTarget(ETextureFormat format, uint width, uint height);

  rstl::single_ptr< CRenderPass_Bloom > mBloom;
  rstl::single_ptr< CRenderPass_Tonemap > mTonemap;
  CRenderPass_ChromaticAberration mChromaticAberration;
  CScalableRenderTargetTexture mSpareTexture;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mSpare;
};
CHECK_SIZEOF(CRenderPass_PostFX, 0x2a8);
