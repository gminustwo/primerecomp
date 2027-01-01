#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsTextureToken;
struct SScissorTestState;

// The names of the fields are guesses.
struct SBloomData {
  SBloomData();
  SBloomData(const CColor4f& color);

  float mThreshold;
  rstl::reserved_vector< CColor4f, 5 > mColors; // from the smallest picture to the largest, then the bright pass
};
CHECK_SIZEOF(SBloomData, 0x58);

// Puts the glow over the picture in another way. The names of the fields are guesses.
struct SBloomCompositeCallback {
  void (*mFunction)(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, EBlendMode mode,
                    const SScissorTestState& scissor, const rstl::ncrc_ptr< CGraphicsTextureToken >& bloom,
                    void* user);
  void* mUser;
};
CHECK_SIZEOF(SBloomCompositeCallback, 0x10);

// Makes bright things glow: what is brighter than a threshold is made smaller step by step, then larger again. The
// names of the fields are guesses.
class CRenderPass_Bloom {
public:
  struct SBloomTarget {
    SBloomTarget();
    ~SBloomTarget();

    CScalableRenderTargetTexture mTexture;
    rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  };
  CHECK_SIZEOF(SBloomTarget, 0x288);

  CRenderPass_Bloom();
  ~CRenderPass_Bloom();

  void Render(CGraphicsDeviceContext& context, float exposure, const SBloomData& data,
              CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& target, const SScissorTestState& scissor,
              const SBloomCompositeCallback* composite);
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > RenderContribution(CGraphicsDeviceContext& context, float exposure,
                                                                 const SBloomData& data,
                                                                 CGraphicsFrameBufferToken& source);
  void Composite(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, EBlendMode mode,
                 const SScissorTestState& scissor, const rstl::ncrc_ptr< CGraphicsTextureToken >& bloom);

private:
  void Render_Reduce16_Reduce8Exp_Blur(CGraphicsDeviceContext& context, float exposure, const SBloomData& data,
                                       CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& reduced,
                                       CGraphicsFrameBufferToken& bright, CGraphicsFrameBufferToken& spare);
  void RenderDualFilter(CGraphicsDeviceContext& context, float exposure, const SBloomData& data,
                        CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& reduce4,
                        CGraphicsFrameBufferToken& reduce8, CGraphicsFrameBufferToken& reduce16,
                        CGraphicsFrameBufferToken& reduce32, CGraphicsFrameBufferToken& reduce64);
  void Filter(CGraphicsDeviceContext& context, CMaterialInstanceData& material, CGraphicsFrameBufferToken& source,
              CGraphicsFrameBufferToken& target);
  void BrightPass(CGraphicsDeviceContext& context, CMaterialInstanceData& material, float exposure,
                  const SBloomData& data, CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& target);
  void Blur(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& spare,
            CGraphicsFrameBufferToken& target);
  void BrightPassAndFilter(CGraphicsDeviceContext& context, CMaterialInstanceData& material, float exposure,
                           const SBloomData& data, CGraphicsFrameBufferToken& source,
                           CGraphicsFrameBufferToken& target, const CColor4f& color);
  void FilterUp(CGraphicsDeviceContext& context, CMaterialInstanceData& material, CGraphicsFrameBufferToken& source,
                CGraphicsFrameBufferToken& target, bool add, const CColor4f& color);

  rstl::single_ptr< CMaterialInstanceData > mBrightPass;
  rstl::single_ptr< CMaterialInstanceData > mReduceBy16;
  rstl::single_ptr< CMaterialInstanceData > mReduceBy16AndBrightPass;
  rstl::single_ptr< CMaterialInstanceData > mReduceBy4Blur;
  rstl::single_ptr< CMaterialInstanceData > mReduceBy4BlurAndBrightPass;
  rstl::single_ptr< CMaterialInstanceData > mUpscaleBy4Blur;
  rstl::single_ptr< CMaterialInstanceData > mApply;
  rstl::single_ptr< CMaterialInstanceData > mBlurAcross;
  rstl::single_ptr< CMaterialInstanceData > mBlurDown;
  SBloomTarget mReduce4;
  SBloomTarget mReduce8;
  SBloomTarget mBlur; // nobody draws into it
  SBloomTarget mReduce16;
  SBloomTarget mReduce32;
  SBloomTarget mReduce64;
};
CHECK_SIZEOF(CRenderPass_Bloom, 0xf78);
