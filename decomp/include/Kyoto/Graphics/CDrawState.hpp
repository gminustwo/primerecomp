#pragma once

#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Everything about how to draw. Only what was set counts when it is bound or merged into another.
class CDrawState {
public:
  CDrawState();
  CDrawState(CInputStream& in);

  static const CColor4f& GetClearColorBlack();
  static const CColor4f& GetClearColorWhite();
  static CDrawState BuildAllSetDefault();

  void PutTo(COutputStream& out) const;

  void SetCullMode(ECullMode mode);
  void SetFrontFace(EFrontFace face);
  void SetDepthMode(const SDepthModeState& mode);
  void SetDepthBias(const SDepthBiasState& bias);
  void SetStencilMode(const SStencilModeState& mode);
  void SetStencilMask(const SStencilReadWriteMask& mask);
  void SetAlphaToCoverage(const SAlphaToCoverageState& state);
  void SetBlendMode(const SBlendModeState& mode);
  void SetColorMask(const SColorMaskState& mask);
  void SetScissorTest(const SScissorTestState& test);
  void SetFillMode(EFillMode mode);
  void SetClearColor(const CColor4f& color);
  void SetClearDepth(float depth);
  void SetClearStencil(uint stencil);
  void SetRasterControl(const SRasterControlState& control);
  void SetLineWidth(float width);

  // Takes what is set in the other.
  void Merge(const CDrawState& other);

  // The names are guesses.
  inline ECullMode GetCullMode() const { return ECullMode(mCullMode); }
  inline const SRasterControlState& GetRasterControl() const { return mRasterControl; }
  inline void SetSameStates(const CDrawState& other) { mSet = other.mSet; } // which it sets; the name is a guess
  inline EFrontFace GetFrontFace() const { return EFrontFace(mFrontFace); }
  inline const SColorMaskState& GetColorMask() const { return mColorMask; }
  inline float GetClearDepth() const { return mClearDepth; }
  inline bool SetsNothing() const { return mSet == 0; }

private:
  // Names are guesses. All of them together have every bit set.
  enum ESetFlag {
    kSF_BlendMode = 1 << 0,
    kSF_CullMode = 1 << 1,
    kSF_FrontFace = 1 << 2,
    kSF_DepthMode = 1 << 3,
    kSF_StencilMode = 1 << 4,
    kSF_FillMode = 1 << 5,
    kSF_ClearColor = 1 << 6,
    kSF_ClearDepth = 1 << 7,
    kSF_ClearStencil = 1 << 8,
    kSF_ScissorTest = 1 << 9,
    kSF_ColorMask = 1 << 10,
    kSF_StencilMask = 1 << 11,
    kSF_DepthBias = 1 << 12,
    kSF_AlphaToCoverage = 1 << 13,
    kSF_RasterControl = 1 << 14,
    kSF_LineWidth = 1 << 15
  };

  uint mSet;
  uchar mCullMode;
  uchar mFrontFace;
  SDepthModeState mDepthMode;
  SDepthBiasState mDepthBias;
  SStencilModeState mStencilMode;
  SStencilReadWriteMask mStencilMask;
  SAlphaToCoverageState mAlphaToCoverage;
  SBlendModeState mBlendMode;
  SColorMaskState mColorMask;
  SScissorTestState mScissorTest;
  EFillMode mFillMode;
  CColor4f mClearColor;
  float mClearDepth;
  uint mClearStencil;
  SRasterControlState mRasterControl;
  float mLineWidth;

  friend class CGraphicsStateCache_NVN;
  friend class CGraphicsDeviceContext;
  friend class CGraphicsDeviceContext_NVN;
  friend struct SDrawStateLayout;
};
struct SDrawStateLayout {
  CHECK_OFFSETOF(CDrawState, mStencilMode, 0x20);
  CHECK_OFFSETOF(CDrawState, mBlendMode, 0x38);
  CHECK_OFFSETOF(CDrawState, mScissorTest, 0xa4);
  CHECK_OFFSETOF(CDrawState, mRasterControl, 0x104);
};
CHECK_SIZEOF(CDrawState, 0x114);
