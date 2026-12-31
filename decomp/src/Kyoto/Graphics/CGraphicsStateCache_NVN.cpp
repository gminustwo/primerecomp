#include "Kyoto/Graphics/CGraphicsStateCache_NVN.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"

// As big as NVN's targets can be.
static const CAABox2i skNoScissor(0, 0, 0x4000, 0x4000);

static const int skBothFaces = 3;

static inline bool IsOtherColor(const CColor4f& a, const CColor4f& b) {
  return a.GetRed() != b.GetRed() || a.GetGreen() != b.GetGreen() || a.GetBlue() != b.GetBlue() ||
         a.GetAlpha() != b.GetAlpha();
}

static inline int GetEquationNVN(EBlendEquation equation) {
  switch (equation) {
  case kBE_Equation1:
    return 4;
  case kBE_Equation2:
    return 5;
  case kBE_Equation3:
    return 2;
  case kBE_Equation4:
    return 3;
  default:
    return 1;
  }
}

static inline int GetFactorNVN(EBlendFactor factor) {
  static const int skFactors[] = {1,  2,  3,  4,  9,   10, 5,  6,  7, 8,
                                  11, 97, 98, 99, 100, 16, 17, 18, 19};
  return uint(factor) < 19 ? skFactors[factor] : 2;
}

static inline int GetLogicOpNVN(ELogicOp op) {
  static const int skOps[] = {3, 0, 15, 3, 12, 5, 10, 1, 14, 7, 8, 6, 9, 2, 4, 11, 13};
  const uint index = uint(op + 1);
  return index < 17 ? skOps[index] : 3;
}

static inline int GetCompareNVN(ECompareFunction function) {
  static const int skFunctions[] = {1, 8, 6, 2, 4, 3, 7, 5};
  return uint(function) < 8 ? skFunctions[function] : 4;
}

static inline int GetStencilOpNVN(EStencilFunction function) {
  return uint(function - 1) < 7 ? function + 1 : 1;
}

CGraphicsStateCache_NVN::CGraphicsStateCache_NVN()
: mTargetBounds(CAABox2i::BuildInvertedBox())
, mBlendStates(kMaxTargets)
, mBlendModes(kMaxTargets)
, mDirtyBlendStates(~0u)
, mColorState()
, mDepthStencilState()
, mDepthMode(kDM_Always)
, mStencilMode(kStM_Off)
, mPolygonState()
, mChannelMaskState()
, mMultisampleState()
, mDirty(0)
, mDepthClamp(0)
, mCustomSamples(0)
, mPolygonOffsetEnabled(0)
, mStencilWriteMask(0xff)
, mStencilReadMask(0xff)
, mStencilReference(0)
, mCullMode(0xff)
, mFrontFace(0xff)
, mFillMode(EFillMode(-1))
, mBlendColor(1.f, 1.f, 1.f, 1.f)
, mDepthRanges(1, CVector2f(0.f, 1.f))
, mDepthBiasSlope(0.f)
, mDepthBiasConstant(0.f)
, mDepthBiasClamp(0.f)
, mClearColor(0.f, 0.f, 0.f, 1.f)
, mClearDepth(1.f)
, mClearStencil(0)
, mConservativeRaster(kCRE_Disabled)
, mLineWidth(1.f) {}

CGraphicsStateCache_NVN::~CGraphicsStateCache_NVN() {}

void CGraphicsStateCache_NVN::Shutdown() {}

void CGraphicsStateCache_NVN::Init() {
  mDirtyBlendStates = 0xfffffff;
  for (int i = 0; i < mBlendStates.size(); ++i) {
    pfnc_nvnBlendStateSetDefaults(&mBlendStates[i]);
  }
  pfnc_nvnColorStateSetDefaults(&mColorState);
  pfnc_nvnDepthStencilStateSetDefaults(&mDepthStencilState);
  pfnc_nvnPolygonStateSetDefaults(&mPolygonState);
  pfnc_nvnChannelMaskStateSetDefaults(&mChannelMaskState);
  pfnc_nvnMultisampleStateSetDefaults(&mMultisampleState);
  mDepthClamp = 0;
  mCustomSamples = 0;
  mPolygonOffsetEnabled = 0;
}

void CGraphicsStateCache_NVN::Reset() {
  mPending.SetBlendMode(SBlendModeState(kBM_Opaque));
  mPending.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  mPending.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  mPending.SetDepthBias(SDepthBiasState());
  mPending.SetCullMode(kCM_Back);
  mPending.SetFrontFace(kFF_Default);
  mPending.SetFillMode(kFM_Solid);
  mPending.SetAlphaToCoverage(SAlphaToCoverageState::Disabled());
  mPending.SetStencilMask(SStencilReadWriteMask());
  mPending.SetRasterControl(SRasterControlState());
  mPending.SetClearColor(CDrawState::GetClearColorBlack());
  mPending.SetClearDepth(1.f);
  mPending.SetClearStencil(0);
  mTargetBounds = CAABox2i::BuildInvertedBox();
  BindPendingState();
  mDirty = 0xffff;
}

void CGraphicsStateCache_NVN::BindPendingState() {
  for (uint bits = ushort(mPending.mSet); bits != 0; bits &= bits - 1) {
    switch (bits & -bits) {
    case CDrawState::kSF_BlendMode:
      SetBlendMode(mPending.mBlendMode);
      break;
    case CDrawState::kSF_CullMode:
      SetCullMode(ECullMode(mPending.mCullMode));
      break;
    case CDrawState::kSF_FrontFace:
      SetFrontFace(EFrontFace(mPending.mFrontFace));
      break;
    case CDrawState::kSF_DepthMode:
      SetDepthMode(mPending.mDepthMode);
      break;
    case CDrawState::kSF_StencilMode:
      SetStencilMode(mPending.mStencilMode);
      break;
    case CDrawState::kSF_FillMode:
      SetFillMode(mPending.mFillMode);
      break;
    case CDrawState::kSF_ClearColor:
      mClearColor = mPending.mClearColor;
      break;
    case CDrawState::kSF_ClearDepth:
      mClearDepth = mPending.mClearDepth;
      break;
    case CDrawState::kSF_ClearStencil:
      mClearStencil = mPending.mClearStencil;
      break;
    case CDrawState::kSF_ScissorTest:
      SetScissorState(mPending.mScissorTest, mTargetBounds);
      break;
    case CDrawState::kSF_ColorMask:
      SetColorMask(mPending.mColorMask);
      break;
    case CDrawState::kSF_StencilMask:
      SetStencilMask(mPending.mStencilMask);
      break;
    case CDrawState::kSF_DepthBias:
      SetDepthBias(mPending.mDepthBias);
      break;
    case CDrawState::kSF_AlphaToCoverage:
      SetAlphaToCoverage(mPending.mAlphaToCoverage);
      break;
    case CDrawState::kSF_RasterControl:
      SetRasterControl(mPending.mRasterControl);
      break;
    case CDrawState::kSF_LineWidth:
      SetLineWidth(mPending.mLineWidth);
      break;
    }
  }
  mPending.mSet = 0;
}

void CGraphicsStateCache_NVN::Sync(const CGraphicsStateCache_NVN& other,
                                   const CAABox2i& targetBounds) {
  BindExplicitState(other.mBound, targetBounds);
  SetDepthRanges(other.mDepthRanges);
}

void CGraphicsStateCache_NVN::BindExplicitState(const CGraphicsState& state,
                                                const CAABox2i& targetBounds) {
  const uint missing = mBound.mSet & ~state.mSet;
  if (missing != 0) {
    CGraphicsState defaults;
    defaults.mSet = missing;
    BindIndividualState(defaults, targetBounds);
  }
  mBound = state;
  BindIndividualState(state, targetBounds);
}

void CGraphicsStateCache_NVN::SetDepthRanges(
    const rstl::reserved_vector< CVector2f, 16 >& ranges) {
  mDepthRanges = ranges;
  mDirty |= kD_DepthRanges;
}

void CGraphicsStateCache_NVN::Flush(CGraphicsDeviceContext_NVN& context) {
  NVNcommandBuffer& commands = context.Commands();
  BindPendingState();
  if (mDirty == 0) {
    return;
  }
  if (mDirty & kD_Blend) {
    if (mDirtyBlendStates & 1) {
      pfnc_nvnCommandBufferBindBlendState(&commands, &mBlendStates[0]);
    }
    if (mDirtyBlendStates & 2) {
      pfnc_nvnCommandBufferBindBlendState(&commands, &mBlendStates[1]);
    }
    mDirtyBlendStates = 0;
  }
  if (mDirty & kD_Color) {
    pfnc_nvnCommandBufferBindColorState(&commands, &mColorState);
  }
  if (mDirty & kD_DepthStencil) {
    pfnc_nvnCommandBufferBindDepthStencilState(&commands, &mDepthStencilState);
  }
  if (mDirty & kD_StencilMask) {
    pfnc_nvnCommandBufferSetStencilValueMask(&commands, skBothFaces, mStencilReadMask);
    pfnc_nvnCommandBufferSetStencilMask(&commands, skBothFaces, mStencilWriteMask);
    pfnc_nvnCommandBufferSetStencilRef(&commands, skBothFaces, mStencilReference);
  }
  if (mDirty & kD_Polygon) {
    pfnc_nvnCommandBufferBindPolygonState(&commands, &mPolygonState);
  }
  if (mDirty & kD_Multisample) {
    pfnc_nvnCommandBufferBindMultisampleState(&commands, &mMultisampleState);
  }
  if (mDirty & kD_ChannelMask) {
    pfnc_nvnCommandBufferBindChannelMaskState(&commands, &mChannelMaskState);
  }
  if (mDirty & kD_BlendColor) {
    pfnc_nvnCommandBufferSetBlendColor(&commands, reinterpret_cast< const float* >(&mBlendColor));
  }
  if (mDirty & kD_DepthClamp) {
    pfnc_nvnCommandBufferSetDepthClamp(&commands, mDepthClamp);
  }
  if (mDirty & kD_DepthRanges) {
    pfnc_nvnCommandBufferSetDepthRanges(&commands, 0, mDepthRanges.size(),
                                        reinterpret_cast< const float* >(mDepthRanges.data()));
  }
  if (mDirty & kD_PolygonOffset) {
    pfnc_nvnCommandBufferSetPolygonOffsetClamp(&commands, mDepthBiasSlope, mDepthBiasConstant,
                                               mDepthBiasClamp);
  }
  if (mDirty & kD_Scissors) {
    pfnc_nvnCommandBufferSetScissors(&commands, 0, mScissors.size(),
                                     reinterpret_cast< const int* >(mScissors.data()));
  }
  if (mDirty & kD_ConservativeRaster) {
    pfnc_nvnCommandBufferSetConservativeRasterEnable(&commands,
                                                     mConservativeRaster == kCRE_Enabled);
  }
  if (mDirty & kD_LineWidth) {
    pfnc_nvnCommandBufferSetLineWidth(&commands, mLineWidth);
  }
  mDirty = 0;
}

void CGraphicsStateCache_NVN::BindState(const CGraphicsState& state,
                                        const CAABox2i& targetBounds) {
  mBound.Merge(state);
  BindIndividualState(state, targetBounds);
}

void CGraphicsStateCache_NVN::BindIndividualState(const CGraphicsState& state,
                                                  const CAABox2i& targetBounds) {
  mPending.Merge(state);
  mTargetBounds = targetBounds;
}

void CGraphicsStateCache_NVN::BindDefaultState(const CAABox2i& targetBounds) {
  if (mBound.mSet != 0) {
    CGraphicsState defaults;
    defaults.mSet = mBound.mSet;
    mBound = CGraphicsState();
    BindIndividualState(defaults, targetBounds);
  }
}

void CGraphicsStateCache_NVN::BindScissorState(const SScissorTestState& state,
                                               const CAABox2i& targetBounds) {
  mPending.SetScissorTest(state);
  mTargetBounds = targetBounds;
}

void CGraphicsStateCache_NVN::BindDepthRanges(
    const rstl::reserved_vector< CVector2f, 16 >& ranges) {
  SetDepthRanges(ranges);
}

inline void CGraphicsStateCache_NVN::SetTargetBlendMode(int target, const STargetBlendMode& mode) {
  if (!(mode != mBlendModes[target])) {
    return;
  }
  mDirty |= kD_Blend;
  mDirtyBlendStates |= 1u << target;
  mBlendModes[target] = mode;
  NVNblendState* const state = &mBlendStates[target];
  const int colorEquation = GetEquationNVN(mode.mColorEquation);
  const int colorSource = GetFactorNVN(mode.mColorSource);
  const int colorDestination = GetFactorNVN(mode.mColorDestination);
  const int alphaEquation = GetEquationNVN(mode.mAlphaEquation);
  const int alphaSource = GetFactorNVN(mode.mAlphaSource);
  const int alphaDestination = GetFactorNVN(mode.mAlphaDestination);
  pfnc_nvnBlendStateSetBlendTarget(state, target);
  pfnc_nvnBlendStateSetBlendEquation(state, colorEquation, alphaEquation);
  pfnc_nvnBlendStateSetBlendFunc(state, colorSource, colorDestination, alphaSource,
                                 alphaDestination);
  if (IsOtherColor(mode.mConstant, mBlendColor)) {
    mBlendColor = mode.mConstant;
    mDirty |= kD_BlendColor;
  }
  pfnc_nvnColorStateSetBlendEnable(&mColorState, target, !mode.IsBlendOff());
  pfnc_nvnColorStateSetLogicOp(&mColorState,
                               mode.IsLogicOpOff() ? 3 : GetLogicOpNVN(mode.mLogicOp));
  mDirty |= kD_Color;
}

void CGraphicsStateCache_NVN::SetBlendMode(const SBlendModeState& mode) {
  const uint targets = mode.mTargetMask;
  if (targets == 0) {
    return;
  }
  if (targets & 1) {
    SetTargetBlendMode(0, mode.GetTargetBlendMode(kBMT_Target0));
  }
  if (targets & 2) {
    // One for all of them is at the first place.
    SetTargetBlendMode(1, mode.GetTargetBlendMode(EBlendModeTarget(targets != ~0u)));
  }
}

void CGraphicsStateCache_NVN::SetCullMode(ECullMode mode) {
  const uchar value = uchar(mode);
  if (mCullMode != value) {
    mCullMode = value;
    pfnc_nvnPolygonStateSetCullFace(&mPolygonState,
                                    value == kCM_Back ? 2 : value == kCM_Front ? 1 : 0);
    mDirty |= kD_Polygon;
  }
}

void CGraphicsStateCache_NVN::SetFrontFace(EFrontFace face) {
  const uchar value = uchar(face);
  if (mFrontFace != value) {
    mFrontFace = value;
    pfnc_nvnPolygonStateSetFrontFace(&mPolygonState, value != 1);
    mDirty |= kD_Polygon;
  }
}

void CGraphicsStateCache_NVN::SetDepthMode(const SDepthModeState& mode) {
  if (mDepthMode != mode) {
    mDepthMode = mode;
    // NVN writes no depth without the test.
    const bool write = mode.mWrite == kDWE_Enabled;
    const bool test = mode.mTest == kDTE_Enabled;
    const ECompareFunction function = test ? mode.mFunction : ECompareFunction(1);
    pfnc_nvnDepthStencilStateSetDepthTestEnable(&mDepthStencilState, test || write);
    pfnc_nvnDepthStencilStateSetDepthWriteEnable(&mDepthStencilState, write);
    pfnc_nvnDepthStencilStateSetDepthFunc(&mDepthStencilState, GetCompareNVN(function));
    mDirty |= kD_DepthStencil;
  }
}

void CGraphicsStateCache_NVN::SetFillMode(EFillMode mode) {
  // mFillMode is never set, so this always changes it, as in the game.
  if (mFillMode != mode) {
    pfnc_nvnPolygonStateSetPolygonMode(&mPolygonState, mode != EFillMode(0) ? 2 : 1);
    mDirty |= kD_Polygon;
  }
}

void CGraphicsStateCache_NVN::SetScissorState(const SScissorTestState& state,
                                              const CAABox2i& targetBounds) {
  int count = state.mBoxes.size();
  const CAABox2i* boxes = state.mBoxes.data();
  if (count == 0) {
    count = 1;
    boxes = &skNoScissor;
  } else if (count > kMaxViewports) {
    return;
  }
  if (count == mScissorBoxes.size()) {
    int i = 0;
    while (i < count && mScissorBoxes[i].GetMinPoint() == boxes[i].GetMinPoint() &&
           mScissorBoxes[i].GetMaxPoint() == boxes[i].GetMaxPoint()) {
      ++i;
    }
    if (i == count) {
      return;
    }
  }
  mScissors.resize_uninitialized(count);
  mScissorBoxes.clear();
  mDirty |= kD_Scissors;
  const uint height = uint(targetBounds.GetHeight());
  for (int i = 0; i < count; ++i) {
    const CAABox2i box = CGraphicsMath::ConvertViewportBoxToNativeI(boxes[i], height);
    SScissorParams& scissor = mScissors[i];
    scissor.mX = box.GetMinPoint().GetX();
    scissor.mY = box.GetMinPoint().GetY();
    scissor.mWidth = box.GetWidth();
    scissor.mHeight = box.GetHeight();
    mScissorBoxes.push_back(boxes[i]);
  }
}

void CGraphicsStateCache_NVN::SetColorMask(const SColorMaskState& mask) {
  const uint channels = mask.mChannels.GetBits();
  int target = 0;
  for (uint targets = mask.mTargets; targets != 0; targets >>= 1, ++target) {
    if (targets & 1) {
      pfnc_nvnChannelMaskStateSetChannelMask(&mChannelMaskState, target, channels & 1,
                                             channels >> 1 & 1, channels >> 2 & 1,
                                             channels >> 3 & 1);
    }
  }
  mDirty |= kD_ChannelMask;
}

void CGraphicsStateCache_NVN::SetStencilMode(const SStencilModeState& mode) {
  if (mStencilMode != mode) {
    mStencilMode = mode;
    const int function = GetCompareNVN(mode.mFunction);
    const int op10 = GetStencilOpNVN(mode.x10_);
    const int opC = GetStencilOpNVN(mode.xc_);
    const int op8 = GetStencilOpNVN(mode.x8_);
    pfnc_nvnDepthStencilStateSetStencilTestEnable(&mDepthStencilState,
                                                  mode.mTest == kSTE_Enabled);
    pfnc_nvnDepthStencilStateSetStencilFunc(&mDepthStencilState, skBothFaces, function);
    pfnc_nvnDepthStencilStateSetStencilOp(&mDepthStencilState, skBothFaces, op10, opC, op8);
    mDirty |= kD_DepthStencil;
  }
}

void CGraphicsStateCache_NVN::SetStencilMask(const SStencilReadWriteMask& mask) {
  mStencilWriteMask = mask.mWriteMask;
  mStencilReadMask = mask.mReadMask;
  mStencilReference = mask.mReference;
  mDirty |= kD_StencilMask;
}

void CGraphicsStateCache_NVN::SetDepthBias(const SDepthBiasState& bias) {
  mDepthBiasConstant = bias.mConstant;
  mDepthBiasSlope = bias.mSlope;
  mDepthBiasClamp = bias.mClamp;
  mDirty |= kD_PolygonOffset;
  const bool enabled = !(__builtin_fabsf(bias.mConstant) < 1e-05f) ||
                       !(__builtin_fabsf(bias.mSlope) < 1e-05f) ||
                       !(__builtin_fabsf(bias.mClamp) < 1e-05f);
  if (enabled != bool(mPolygonOffsetEnabled)) {
    mPolygonOffsetEnabled = enabled;
    pfnc_nvnPolygonStateSetPolygonOffsetEnables(&mPolygonState, enabled ? 7 : 0);
    mDirty |= kD_Polygon;
  }
}

void CGraphicsStateCache_NVN::SetAlphaToCoverage(const SAlphaToCoverageState& state) {
  pfnc_nvnMultisampleStateSetAlphaToCoverageEnable(&mMultisampleState, state.mEnabled);
  mDirty |= kD_Multisample;
}

void CGraphicsStateCache_NVN::SetRasterControl(const SRasterControlState& control) {
  const bool clamp = control.mDepthClip == kDCE_Disabled;
  if (clamp != bool(mDepthClamp)) {
    mDepthClamp = clamp;
    mDirty |= kD_DepthClamp;
  }
  const bool customSamples = control.mSamplePattern != kMSP_Default;
  if (customSamples != bool(mCustomSamples)) {
    mCustomSamples = customSamples;
    mDirty |= kD_Multisample;
    pfnc_nvnMultisampleStateSetSampleLocationsEnable(&mMultisampleState, customSamples);
    pfnc_nvnMultisampleStateSetSampleLocationsGridEnable(&mMultisampleState, 0);
    if (control.mSamplePattern == EMultiSamplePattern(1)) {
      static const float skLocations[] = {0.25f, 0.25f, 0.75f, 0.25f, 0.25f, 0.75f, 0.75f, 0.75f};
      pfnc_nvnMultisampleStateSetMultisampleEnable(&mMultisampleState, 1);
      pfnc_nvnMultisampleStateSetSampleLocations(&mMultisampleState, 0, 4, skLocations);
      pfnc_nvnMultisampleStateSetSamples(&mMultisampleState, 4);
    } else if (control.mSamplePattern == kMSP_Default) {
      pfnc_nvnMultisampleStateSetSamples(&mMultisampleState, 0);
      pfnc_nvnMultisampleStateSetMultisampleEnable(&mMultisampleState, 0);
    }
  }
  SetConservativeRaster(control.mConservative);
}

void CGraphicsStateCache_NVN::SetLineWidth(float width) {
  mLineWidth = width;
  mDirty |= kD_LineWidth;
}

void CGraphicsStateCache_NVN::SetConservativeRaster(EConservativeRasterEnabled enabled) {
  if (mConservativeRaster != enabled) {
    mConservativeRaster = enabled;
    mDirty |= kD_ConservativeRaster;
  }
}

ECullMode CGraphicsStateCache_NVN::GetCullMode() const { return ECullMode(mPending.mCullMode); }

EFrontFace CGraphicsStateCache_NVN::GetFrontFace() const {
  return EFrontFace(mPending.mFrontFace);
}

bool CGraphicsStateCache_NVN::SScissorParams::operator==(const SScissorParams& other) const {
  return mX == other.mX && mY == other.mY && mWidth == other.mWidth && mHeight == other.mHeight;
}

bool CGraphicsStateCache_NVN::SScissorParams::operator!=(const SScissorParams& other) const {
  return !(*this == other);
}
