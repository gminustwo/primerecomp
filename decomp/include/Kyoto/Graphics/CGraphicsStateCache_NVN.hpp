#pragma once

#include "Kyoto/Graphics/CDrawState.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "nvn/nvn.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsDeviceContext_NVN;

// How a context draws. What is bound waits in the pending state; Flush gives NVN what is different
// from last time.
class CGraphicsStateCache_NVN {
public:
  static const int kMaxTargets = 2;
  static const int kMaxViewports = 16;

  CGraphicsStateCache_NVN();
  ~CGraphicsStateCache_NVN();

  void Init();
  void Shutdown();
  void Reset();
  void Sync(const CGraphicsStateCache_NVN& other, const CAABox2i& targetBounds);
  void Flush(CGraphicsDeviceContext_NVN& context);

  // Merges it into the bound state.
  void BindState(const CGraphicsState& state, const CAABox2i& targetBounds);
  // Replaces the bound state; what isn't set in the new one goes back to the default.
  void BindExplicitState(const CGraphicsState& state, const CAABox2i& targetBounds);
  // Leaves the bound state as it is.
  void BindIndividualState(const CGraphicsState& state, const CAABox2i& targetBounds);
  void BindDefaultState(const CAABox2i& targetBounds);
  void BindScissorState(const SScissorTestState& state, const CAABox2i& targetBounds);
  void BindDepthRanges(const rstl::reserved_vector< CVector2f, 16 >& ranges);

  inline const CGraphicsState& GetBoundState() const { return mBound; }
  inline const CDrawState& GetPendingState() const { return mPending; }
  inline const rstl::reserved_vector< CVector2f, 16 >& GetDepthRanges() const {
    return mDepthRanges;
  }
  // Has the next Flush send everything again.
  inline void MarkAllDirty() { mDirty = 0xffff; }

private:
  // Each rectangle as NVN has it. The names of the fields are guesses.
  struct SScissorParams {
    bool operator==(const SScissorParams& other) const;
    bool operator!=(const SScissorParams& other) const;

    int mX;
    int mY;
    int mWidth;
    int mHeight;
  };
  CHECK_SIZEOF(SScissorParams, 0x10);

  // One bit for each call of Flush, in their order but for the stencil's.
  enum EDirty {
    kD_Blend = 1 << 0,
    kD_Color = 1 << 1,
    kD_DepthStencil = 1 << 2,
    kD_Polygon = 1 << 3,
    kD_ChannelMask = 1 << 4,
    kD_Multisample = 1 << 5,
    kD_BlendColor = 1 << 6,
    kD_DepthClamp = 1 << 7,
    kD_DepthRanges = 1 << 8,
    kD_PolygonOffset = 1 << 9,
    kD_StencilMask = 1 << 10,
    kD_Scissors = 1 << 11,
    kD_ConservativeRaster = 1 << 12,
    kD_LineWidth = 1 << 13
  };

  void BindPendingState();
  void SetDepthRanges(const rstl::reserved_vector< CVector2f, 16 >& ranges);
  void SetBlendMode(const SBlendModeState& mode);
  inline void SetTargetBlendMode(int target, const STargetBlendMode& mode);
  void SetCullMode(ECullMode mode);
  void SetFrontFace(EFrontFace face);
  void SetDepthMode(const SDepthModeState& mode);
  void SetFillMode(EFillMode mode);
  void SetScissorState(const SScissorTestState& state, const CAABox2i& targetBounds);
  void SetColorMask(const SColorMaskState& mask);
  void SetStencilMode(const SStencilModeState& mode);
  void SetStencilMask(const SStencilReadWriteMask& mask);
  void SetDepthBias(const SDepthBiasState& bias);
  void SetAlphaToCoverage(const SAlphaToCoverageState& state);
  void SetRasterControl(const SRasterControlState& control);
  void SetLineWidth(float width);
  void SetConservativeRaster(EConservativeRasterEnabled enabled);
  ECullMode GetCullMode() const;
  EFrontFace GetFrontFace() const;

  CGraphicsState mBound;
  CDrawState mPending;
  CAABox2i mTargetBounds;
  rstl::reserved_vector< NVNblendState, kMaxTargets > mBlendStates;
  // What NVN has now.
  rstl::reserved_vector< STargetBlendMode, kMaxTargets > mBlendModes;
  uint mDirtyBlendStates;
  NVNcolorState mColorState;
  NVNdepthStencilState mDepthStencilState;
  SDepthModeState mDepthMode;
  SStencilModeState mStencilMode;
  NVNpolygonState mPolygonState;
  NVNchannelMaskState mChannelMaskState;
  NVNmultisampleState mMultisampleState;
  ushort mDirty;
  uchar mDepthClamp : 1;
  uchar mCustomSamples : 1;
  uchar mPolygonOffsetEnabled : 1;
  uchar mStencilWriteMask;
  uchar mStencilReadMask;
  uchar mStencilReference;
  uchar mCullMode;
  uchar mFrontFace;
  EFillMode mFillMode;
  CColor4f mBlendColor;
  rstl::reserved_vector< CVector2f, 16 > mDepthRanges;
  float mDepthBiasSlope;
  float mDepthBiasConstant;
  float mDepthBiasClamp;
  CColor4f mClearColor;
  float mClearDepth;
  uint mClearStencil;
  rstl::reserved_vector< SScissorParams, 16 > mScissors;
  rstl::reserved_vector< CAABox2i, 16 > mScissorBoxes; // what they were made from
  EConservativeRasterEnabled mConservativeRaster;
  float mLineWidth;

  friend struct SGraphicsStateCacheLayout_NVN;
};
CHECK_SIZEOF(CGraphicsStateCache_NVN, 0x5e0);
