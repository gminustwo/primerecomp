#include "Kyoto/Graphics/RenderStates.hpp"

#include "Kyoto/Graphics/CDrawState.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

struct SBlendFactors {
  EBlendMode mMode;
  EBlendEquation mEquation;
  EBlendFactor mSource;
  EBlendFactor mDestination;
};

static const struct {
  EDepthTestEnabled mTest;
  ECompareFunction mFunction;
  EDepthWriteEnabled mWrite;
} skDepthModes[] = {
    {kDTE_Enabled, kCF_Greater, kDWE_Enabled},
    {kDTE_Disabled, ECompareFunction(1), kDWE_Disabled},
    {kDTE_Enabled, kCF_Greater, kDWE_Disabled},
    {kDTE_Disabled, ECompareFunction(1), kDWE_Enabled},
    {kDTE_Enabled, ECompareFunction(7), kDWE_Disabled},
    {kDTE_Enabled, ECompareFunction(5), kDWE_Disabled},
};

static const struct {
  EStencilTestEnabled mTest;
  ECompareFunction mFunction;
  EStencilFunction x8_;
  EStencilFunction xc_;
  EStencilFunction x10_;
} skStencilModes[] = {
    {kSTE_Disabled, ECompareFunction(0), kStF_Function0, kStF_Function0, kStF_Function0},
    {kSTE_Enabled, ECompareFunction(1), kStF_Function2, kStF_Function0, kStF_Function0},
    {kSTE_Enabled, ECompareFunction(2), kStF_Function0, kStF_Function0, kStF_Function0},
};

static const SBlendFactors skColorFactors[] = {
    {kBM_Opaque, kBE_Add, kBF_One, kBF_Zero},
    {kBM_Add, kBE_Add, kBF_One, kBF_One},
    {kBM_Alpha, kBE_Add, kBF_SourceAlpha, kBF_OneMinusSourceAlpha},
    {kBM_Mode3, kBE_Add, kBF_Zero, kBF_SourceAlpha},
    {kBM_Mode4, kBE_Add, kBF_Zero, kBF_Zero},
    {kBM_PremultipliedAlpha, kBE_Add, kBF_One, kBF_OneMinusSourceAlpha},
    {kBM_Additive, kBE_Add, kBF_SourceAlpha, kBF_One},
    {kBM_Mode7, kBE_Equation1, kBF_One, kBF_One},
    {kBM_Mode8, kBE_Equation2, kBF_One, kBF_One},
    {kBM_Multiply, kBE_Add, kBF_DestinationColor, kBF_Zero},
    {kBM_Mode10, kBE_Add, kBF_One, kBF_Factor16},
    {kBM_Mode11, kBE_Equation4, kBF_One, kBF_One},
    {kBM_Mode12, kBE_Equation3, kBF_One, kBF_One},
    {kBM_Mode13, kBE_Equation4, kBF_SourceAlpha, kBF_One},
    {kBM_Mode14, kBE_Equation3, kBF_SourceAlpha, kBF_One},
};

static const SBlendFactors skAlphaFactors[] = {
    {kBM_Opaque, kBE_Add, kBF_One, kBF_Zero},
    {kBM_Add, kBE_Add, kBF_Zero, kBF_One},
    {kBM_Alpha, kBE_Add, kBF_One, kBF_OneMinusSourceAlpha},
    {kBM_Mode3, kBE_Add, kBF_Zero, kBF_SourceAlpha},
    {kBM_Mode4, kBE_Add, kBF_Zero, kBF_Zero},
    {kBM_PremultipliedAlpha, kBE_Add, kBF_One, kBF_OneMinusSourceAlpha},
    {kBM_Additive, kBE_Add, kBF_SourceAlpha, kBF_One},
    {kBM_Mode7, kBE_Equation1, kBF_One, kBF_One},
    {kBM_Mode8, kBE_Equation2, kBF_One, kBF_One},
    {kBM_Multiply, kBE_Add, kBF_One, kBF_Zero},
    {kBM_Mode10, kBE_Add, kBF_One, kBF_OneMinusSourceAlpha},
    {kBM_Mode11, kBE_Equation4, kBF_One, kBF_One},
    {kBM_Mode12, kBE_Equation3, kBF_One, kBF_One},
    {kBM_Mode13, kBE_Equation4, kBF_SourceAlpha, kBF_One},
    {kBM_Mode14, kBE_Equation3, kBF_SourceAlpha, kBF_One},
};

const CColor4f STargetBlendMode::skDefaultConstantColor(1.0f, 1.0f, 1.0f, 1.0f);

static EMultiSamplePattern sDefaultSamplePattern = kMSP_Default;
static EDepthClipEnabled sDefaultDepthClip = kDCE_Enabled;

static const CColor4f skClearColorBlack(0.0f, 0.0f, 0.0f, 0.0f);
static const CColor4f skClearColorWhite(1.0f, 1.0f, 1.0f, 1.0f);

static inline bool IsSame(const CColor4f& a, const CColor4f& b) {
  return a.GetRed() == b.GetRed() && a.GetGreen() == b.GetGreen() && a.GetBlue() == b.GetBlue() &&
         a.GetAlpha() == b.GetAlpha();
}

static inline bool IsSame(const CAABox2i& a, const CAABox2i& b) {
  return a.GetMinPoint() == b.GetMinPoint() && a.GetMaxPoint() == b.GetMaxPoint();
}

SDepthModeState::SDepthModeState(EDepthMode mode)
: mTest(skDepthModes[mode].mTest)
, mFunction(skDepthModes[mode].mFunction)
, mWrite(skDepthModes[mode].mWrite) {}

SDepthModeState::SDepthModeState(EDepthTestEnabled test, ECompareFunction function,
                                 EDepthWriteEnabled write)
: mTest(test), mFunction(function), mWrite(write) {}

SDepthModeState::SDepthModeState(CInputStream& in)
: mTest(EDepthTestEnabled(in.ReadInt32()))
, mFunction(ECompareFunction(in.ReadInt32()))
, mWrite(EDepthWriteEnabled(in.ReadInt32())) {}

void SDepthModeState::PutTo(COutputStream& out) const {
  out.WriteInt32(mTest);
  out.WriteInt32(mFunction);
  out.WriteInt32(mWrite);
}

bool SDepthModeState::operator==(const SDepthModeState& other) const {
  return mTest == other.mTest && mFunction == other.mFunction && mWrite == other.mWrite;
}

bool SDepthModeState::operator!=(const SDepthModeState& other) const { return !(*this == other); }

SDepthBiasState::SDepthBiasState() : mConstant(0.0f), mSlope(0.0f), mClamp(0.0f) {}

SDepthBiasState::SDepthBiasState(float constant, float slope, float clamp)
: mConstant(constant), mSlope(slope), mClamp(clamp) {}

SDepthBiasState::SDepthBiasState(CInputStream& in)
: mConstant(in.ReadReal32()), mSlope(in.ReadReal32()), mClamp(in.ReadReal32()) {}

void SDepthBiasState::PutTo(COutputStream& out) const {
  out.WriteReal32(mConstant);
  out.WriteReal32(mSlope);
  out.WriteReal32(mClamp);
}

SStencilModeState::SStencilModeState(EStencilMode mode)
: mTest(skStencilModes[mode].mTest)
, mFunction(skStencilModes[mode].mFunction)
, x8_(skStencilModes[mode].x8_)
, xc_(skStencilModes[mode].xc_)
, x10_(skStencilModes[mode].x10_) {}

SStencilModeState::SStencilModeState(EStencilTestEnabled test, ECompareFunction function,
                                     EStencilFunction x8, EStencilFunction xc,
                                     EStencilFunction x10)
: mTest(test), mFunction(function), x8_(x8), xc_(xc), x10_(x10) {}

SStencilModeState::SStencilModeState(CInputStream& in)
: mTest(EStencilTestEnabled(in.ReadInt32()))
, mFunction(ECompareFunction(in.ReadInt32()))
, x8_(EStencilFunction(in.ReadInt32()))
, xc_(EStencilFunction(in.ReadInt32()))
, x10_(EStencilFunction(in.ReadInt32())) {}

void SStencilModeState::PutTo(COutputStream& out) const {
  out.WriteInt32(mTest);
  out.WriteInt32(mFunction);
  out.WriteInt32(x8_);
  out.WriteInt32(xc_);
  out.WriteInt32(x10_);
}

bool SStencilModeState::operator==(const SStencilModeState& other) const {
  return mTest == other.mTest && mFunction == other.mFunction && x8_ == other.x8_ &&
         xc_ == other.xc_ && x10_ == other.x10_;
}

bool SStencilModeState::operator!=(const SStencilModeState& other) const {
  return !(*this == other);
}

SStencilReadWriteMask::SStencilReadWriteMask() : mReference(0), mReadMask(0xff), mWriteMask(0xff) {}

SStencilReadWriteMask::SStencilReadWriteMask(uchar reference, uchar readMask, uchar writeMask)
: mReference(reference), mReadMask(readMask), mWriteMask(writeMask) {}

SStencilReadWriteMask::SStencilReadWriteMask(CInputStream& in)
: mReference(in.ReadUint8()), mReadMask(in.ReadUint8()), mWriteMask(in.ReadUint8()) {}

void SStencilReadWriteMask::PutTo(COutputStream& out) const {
  out.WriteUint8(mReference);
  out.WriteUint8(mReadMask);
  out.WriteUint8(mWriteMask);
}

SAlphaToCoverageState SAlphaToCoverageState::Enabled() { return SAlphaToCoverageState(true); }

SAlphaToCoverageState SAlphaToCoverageState::Disabled() { return SAlphaToCoverageState(false); }

SAlphaToCoverageState::SAlphaToCoverageState(bool enabled) : mEnabled(enabled) {}

SAlphaToCoverageState::SAlphaToCoverageState(CInputStream& in) : mEnabled(in.ReadBool()) {}

void SAlphaToCoverageState::PutTo(COutputStream& out) const { out.WriteBool(mEnabled); }

STargetBlendMode::STargetBlendMode()
: mMode(kBM_Opaque)
, mColorEquation(kBE_Add)
, mColorSource(kBF_One)
, mColorDestination(kBF_Zero)
, mAlphaEquation(kBE_Add)
, mAlphaSource(kBF_One)
, mAlphaDestination(kBF_Zero)
, mConstant(skDefaultConstantColor)
, mLogicOp(kLO_None) {}

STargetBlendMode::STargetBlendMode(EBlendMode mode)
: mMode(mode)
, mColorEquation(skColorFactors[mode].mEquation)
, mColorSource(skColorFactors[mode].mSource)
, mColorDestination(skColorFactors[mode].mDestination)
, mAlphaEquation(skAlphaFactors[mode].mEquation)
, mAlphaSource(skAlphaFactors[mode].mSource)
, mAlphaDestination(skAlphaFactors[mode].mDestination)
, mConstant(skDefaultConstantColor)
, mLogicOp(kLO_None) {}

STargetBlendMode::STargetBlendMode(EBlendEquation colorEquation, EBlendFactor colorSource,
                                   EBlendFactor colorDestination, EBlendEquation alphaEquation,
                                   EBlendFactor alphaSource, EBlendFactor alphaDestination,
                                   const CColor4f& constant)
: mMode(EBlendMode(-1))
, mColorEquation(colorEquation)
, mColorSource(colorSource)
, mColorDestination(colorDestination)
, mAlphaEquation(alphaEquation)
, mAlphaSource(alphaSource)
, mAlphaDestination(alphaDestination)
, mConstant(constant)
, mLogicOp(kLO_None) {}

STargetBlendMode::STargetBlendMode(ELogicOp op)
: mMode(kBM_Opaque)
, mColorEquation(kBE_Add)
, mColorSource(kBF_One)
, mColorDestination(kBF_Zero)
, mAlphaEquation(kBE_Add)
, mAlphaSource(kBF_One)
, mAlphaDestination(kBF_Zero)
, mConstant(skDefaultConstantColor)
, mLogicOp(op) {}

STargetBlendMode::STargetBlendMode(CInputStream& in)
: mMode(EBlendMode(in.ReadInt32()))
, mColorEquation(EBlendEquation(in.ReadInt32()))
, mColorSource(EBlendFactor(in.ReadInt32()))
, mColorDestination(EBlendFactor(in.ReadInt32()))
, mAlphaEquation(EBlendEquation(in.ReadInt32()))
, mAlphaSource(EBlendFactor(in.ReadInt32()))
, mAlphaDestination(EBlendFactor(in.ReadInt32()))
, mConstant(in)
, mLogicOp(ELogicOp(in.ReadInt32())) {}

void STargetBlendMode::PutTo(COutputStream& out) const {
  out.WriteInt32(mMode);
  out.WriteInt32(mColorEquation);
  out.WriteInt32(mColorSource);
  out.WriteInt32(mColorDestination);
  out.WriteInt32(mAlphaEquation);
  out.WriteInt32(mAlphaSource);
  out.WriteInt32(mAlphaDestination);
  mConstant.PutTo(out);
  out.WriteInt32(mLogicOp);
}

bool STargetBlendMode::IsBlendOff() const {
  return mColorSource == kBF_One && mAlphaSource == kBF_One && mColorDestination == kBF_Zero &&
         mAlphaDestination == kBF_Zero && mColorEquation == kBE_Add && mAlphaEquation == kBE_Add;
}

bool STargetBlendMode::IsLogicOpOff() const { return mLogicOp == kLO_None; }

bool STargetBlendMode::operator==(const STargetBlendMode& other) const {
  return mMode == other.mMode && mColorEquation == other.mColorEquation &&
         mColorSource == other.mColorSource && mColorDestination == other.mColorDestination &&
         mAlphaEquation == other.mAlphaEquation && mAlphaSource == other.mAlphaSource &&
         mAlphaDestination == other.mAlphaDestination && IsSame(mConstant, other.mConstant) &&
         mLogicOp == other.mLogicOp;
}

bool STargetBlendMode::operator!=(const STargetBlendMode& other) const {
  return !(*this == other);
}

SBlendModeState::SBlendModeState(EBlendMode mode) : mTargetMask(~0u) {
  mTargets.push_back(STargetBlendMode(mode));
}

SBlendModeState::SBlendModeState(EBlendEquation colorEquation, EBlendFactor colorSource,
                                 EBlendFactor colorDestination, EBlendEquation alphaEquation,
                                 EBlendFactor alphaSource, EBlendFactor alphaDestination,
                                 const CColor4f& constant)
: mTargetMask(~0u) {
  mTargets.push_back(STargetBlendMode(colorEquation, colorSource, colorDestination, alphaEquation,
                                      alphaSource, alphaDestination, constant));
}

SBlendModeState::SBlendModeState(ELogicOp op) : mTargetMask(~0u) {
  mTargets.push_back(STargetBlendMode(op));
}

SBlendModeState::SBlendModeState(std::initializer_list< STargetBlendMode > targets)
: mTargetMask(~(~0u << targets.size())) {
  for (const STargetBlendMode& target : targets) {
    mTargets.push_back(target);
  }
}

SBlendModeState::SBlendModeState(CInputStream& in) : mTargetMask(in.ReadUint32()), mTargets(in) {}

void SBlendModeState::PutTo(COutputStream& out) const {
  out.WriteUint32(mTargetMask);
  mTargets.PutTo(out);
}

const STargetBlendMode& SBlendModeState::GetTargetBlendMode(EBlendModeTarget target) const {
  return mTargets[target];
}

SColorMaskState SColorMaskState::FullColorWrite(uchar targets) {
  return SColorMaskState(TChannels((1 << kCC_Max) - 1), targets);
}

SColorMaskState SColorMaskState::NoColorWrite(uchar targets) {
  return SColorMaskState(TChannels(), targets);
}

SColorMaskState::SColorMaskState(TChannels channels, uchar targets)
: mChannels(channels), mTargets(targets) {}

SColorMaskState::SColorMaskState(CInputStream& in)
: mChannels(in.ReadUint8()), mTargets(in.ReadUint8()) {}

void SColorMaskState::PutTo(COutputStream& out) const {
  out.WriteUint8(mChannels.GetBits());
  out.WriteUint8(mTargets);
}

SScissorTestState SScissorTestState::Enabled(const CAABox2i& box) {
  return SScissorTestState(rstl::reserved_vector< CAABox2i, 4 >(1, box));
}

SScissorTestState SScissorTestState::Enabled(const rstl::reserved_vector< CAABox2i, 4 >& boxes) {
  return SScissorTestState(boxes);
}

SScissorTestState SScissorTestState::Disabled() {
  return SScissorTestState(rstl::reserved_vector< CAABox2i, 4 >());
}

SScissorTestState::SScissorTestState(const rstl::reserved_vector< CAABox2i, 4 >& boxes)
: mBoxes(boxes) {}

SScissorTestState::SScissorTestState(CInputStream& in) : mBoxes(in) {}

void SScissorTestState::PutTo(COutputStream& out) const { mBoxes.PutTo(out); }

bool SScissorTestState::operator==(const SScissorTestState& other) const {
  if (mBoxes.size() != other.mBoxes.size()) {
    return false;
  }
  const CAABox2i* theirs = other.mBoxes.begin();
  const CAABox2i* ours = mBoxes.begin();
  while (ours != mBoxes.end() && IsSame(*ours, *theirs)) {
    ++ours;
    ++theirs;
  }
  return ours == mBoxes.end();
}

EMultiSamplePattern SRasterControlState::GetDefaultSamplePattern() {
  return sDefaultSamplePattern;
}

void SRasterControlState::SetDefaultSamplePattern(EMultiSamplePattern pattern) {
  sDefaultSamplePattern = pattern;
}

void SRasterControlState::SetDefaultDepthClip(EDepthClipEnabled depthClip) {
  sDefaultDepthClip = depthClip;
}

SRasterControlState::SRasterControlState()
: mDepthClip(sDefaultDepthClip)
, mSamplePattern(sDefaultSamplePattern)
, mConservative(kCRE_Disabled) {}

SRasterControlState::SRasterControlState(EDepthClipEnabled depthClip)
: mDepthClip(depthClip)
, mSamplePattern(sDefaultSamplePattern)
, mConservative(kCRE_Disabled) {}

SRasterControlState::SRasterControlState(EDepthClipEnabled depthClip, EMultiSamplePattern pattern)
: mDepthClip(depthClip), mSamplePattern(pattern), mConservative(kCRE_Disabled) {}

SRasterControlState::SRasterControlState(EDepthClipEnabled depthClip,
                                         EConservativeRasterEnabled conservative)
: mDepthClip(depthClip), mSamplePattern(sDefaultSamplePattern), mConservative(conservative) {}

SRasterControlState::SRasterControlState(EDepthClipEnabled depthClip, EMultiSamplePattern pattern,
                                         EConservativeRasterEnabled conservative)
: mDepthClip(depthClip), mSamplePattern(pattern), mConservative(conservative) {}

SRasterControlState::SRasterControlState(CInputStream& in)
: mDepthClip(EDepthClipEnabled(in.ReadInt32()))
, mSamplePattern(EMultiSamplePattern(in.ReadInt32())) {}

void SRasterControlState::PutTo(COutputStream& out) const {
  out.WriteInt32(mDepthClip);
  out.WriteInt32(mSamplePattern);
}

const CColor4f& CDrawState::GetClearColorBlack() { return skClearColorBlack; }

const CColor4f& CDrawState::GetClearColorWhite() { return skClearColorWhite; }

CDrawState CDrawState::BuildAllSetDefault() {
  CDrawState state;
  state.mSet = ~0u;
  return state;
}

CDrawState::CDrawState()
: mSet(0)
, mCullMode(kCM_Back)
, mFrontFace(kFF_Default)
, mDepthMode(kDM_TestAndWrite)
, mStencilMode(kStM_Off)
, mAlphaToCoverage(false)
, mBlendMode(kBM_Opaque)
, mColorMask(SColorMaskState::FullColorWrite(0xff))
, mScissorTest(SScissorTestState::Disabled())
, mFillMode(kFM_Solid)
, mClearColor(0.0f, 0.0f, 0.0f, 1.0f)
, mClearDepth(1.0f)
, mClearStencil(0)
, mLineWidth(1.0f) {}

CDrawState::CDrawState(CInputStream& in) : CDrawState() {
  mSet = in.ReadUint32();
  if (mSet & kSF_CullMode) {
    mCullMode = in.ReadUint8();
  }
  if (mSet & kSF_FrontFace) {
    mFrontFace = in.ReadUint8();
  }
  if (mSet & kSF_DepthMode) {
    mDepthMode = SDepthModeState(in);
  }
  if (mSet & kSF_DepthBias) {
    mDepthBias = SDepthBiasState(in);
  }
  if (mSet & kSF_StencilMode) {
    mStencilMode = SStencilModeState(in);
  }
  if (mSet & kSF_StencilMask) {
    mStencilMask = SStencilReadWriteMask(in);
  }
  if (mSet & kSF_AlphaToCoverage) {
    mAlphaToCoverage = SAlphaToCoverageState(in);
  }
  if (mSet & kSF_BlendMode) {
    mBlendMode = SBlendModeState(in);
  }
  if (mSet & kSF_ColorMask) {
    mColorMask = SColorMaskState(in);
  }
  if (mSet & kSF_FillMode) {
    mFillMode = EFillMode(in.ReadInt32());
  }
  if (mSet & kSF_ClearColor) {
    mClearColor = CColor4f(in);
  }
  if (mSet & kSF_ClearDepth) {
    mClearDepth = in.ReadReal32();
  }
  if (mSet & kSF_ClearStencil) {
    mClearStencil = in.ReadUint32();
  }
  if (mSet & kSF_RasterControl) {
    mRasterControl = SRasterControlState(in);
  }
  if (mSet & kSF_ScissorTest) {
    mScissorTest = SScissorTestState(in);
  }
  if (mSet & kSF_LineWidth) {
    mLineWidth = in.ReadReal32();
  }
}

void CDrawState::PutTo(COutputStream& out) const {
  out.WriteUint32(mSet);
  if (mSet & kSF_CullMode) {
    out.WriteUint8(mCullMode);
  }
  if (mSet & kSF_FrontFace) {
    out.WriteUint8(mFrontFace);
  }
  if (mSet & kSF_DepthMode) {
    mDepthMode.PutTo(out);
  }
  if (mSet & kSF_DepthBias) {
    mDepthBias.PutTo(out);
  }
  if (mSet & kSF_StencilMode) {
    mStencilMode.PutTo(out);
  }
  if (mSet & kSF_StencilMask) {
    mStencilMask.PutTo(out);
  }
  if (mSet & kSF_AlphaToCoverage) {
    mAlphaToCoverage.PutTo(out);
  }
  if (mSet & kSF_BlendMode) {
    mBlendMode.PutTo(out);
  }
  if (mSet & kSF_ColorMask) {
    mColorMask.PutTo(out);
  }
  if (mSet & kSF_FillMode) {
    out.WriteInt32(mFillMode);
  }
  if (mSet & kSF_ClearColor) {
    mClearColor.PutTo(out);
  }
  if (mSet & kSF_ClearDepth) {
    out.WriteReal32(mClearDepth);
  }
  if (mSet & kSF_ClearStencil) {
    out.WriteUint32(mClearStencil);
  }
  if (mSet & kSF_RasterControl) {
    mRasterControl.PutTo(out);
  }
  if (mSet & kSF_ScissorTest) {
    mScissorTest.PutTo(out);
  }
  if (mSet & kSF_LineWidth) {
    out.WriteReal32(mLineWidth);
  }
}

void CDrawState::SetCullMode(ECullMode mode) {
  mSet |= kSF_CullMode;
  mCullMode = uchar(mode);
}

void CDrawState::SetFrontFace(EFrontFace face) {
  mSet |= kSF_FrontFace;
  mFrontFace = uchar(face);
}

void CDrawState::SetDepthMode(const SDepthModeState& mode) {
  mSet |= kSF_DepthMode;
  mDepthMode = mode;
}

void CDrawState::SetDepthBias(const SDepthBiasState& bias) {
  mSet |= kSF_DepthBias;
  mDepthBias = bias;
}

void CDrawState::SetStencilMode(const SStencilModeState& mode) {
  mSet |= kSF_StencilMode;
  mStencilMode = mode;
}

void CDrawState::SetStencilMask(const SStencilReadWriteMask& mask) {
  mSet |= kSF_StencilMask;
  mStencilMask = mask;
}

void CDrawState::SetAlphaToCoverage(const SAlphaToCoverageState& state) {
  mSet |= kSF_AlphaToCoverage;
  mAlphaToCoverage = state;
}

void CDrawState::SetBlendMode(const SBlendModeState& mode) {
  mSet |= kSF_BlendMode;
  mBlendMode = mode;
}

void CDrawState::SetColorMask(const SColorMaskState& mask) {
  mSet |= kSF_ColorMask;
  mColorMask = mask;
}

void CDrawState::SetScissorTest(const SScissorTestState& test) {
  mSet |= kSF_ScissorTest;
  mScissorTest = test;
}

void CDrawState::SetFillMode(EFillMode mode) {
  mSet |= kSF_FillMode;
  mFillMode = mode;
}

void CDrawState::SetClearColor(const CColor4f& color) {
  mSet |= kSF_ClearColor;
  mClearColor = color;
}

void CDrawState::SetClearDepth(float depth) {
  mSet |= kSF_ClearDepth;
  mClearDepth = depth;
}

void CDrawState::SetClearStencil(uint stencil) {
  mSet |= kSF_ClearStencil;
  mClearStencil = stencil;
}

void CDrawState::SetRasterControl(const SRasterControlState& control) {
  mSet |= kSF_RasterControl;
  mRasterControl = control;
}

void CDrawState::SetLineWidth(float width) {
  mSet |= kSF_LineWidth;
  mLineWidth = width;
}

void CDrawState::Merge(const CDrawState& other) {
  if (other.mSet & kSF_BlendMode) {
    SetBlendMode(other.mBlendMode);
  }
  if (other.mSet & kSF_CullMode) {
    SetCullMode(ECullMode(other.mCullMode));
  }
  if (other.mSet & kSF_FrontFace) {
    SetFrontFace(EFrontFace(other.mFrontFace));
  }
  if (other.mSet & kSF_DepthMode) {
    SetDepthMode(other.mDepthMode);
  }
  if (other.mSet & kSF_FillMode) {
    SetFillMode(other.mFillMode);
  }
  if (other.mSet & kSF_ClearColor) {
    SetClearColor(other.mClearColor);
  }
  if (other.mSet & kSF_ClearDepth) {
    SetClearDepth(other.mClearDepth);
  }
  if (other.mSet & kSF_ClearStencil) {
    SetClearStencil(other.mClearStencil);
  }
  if (other.mSet & kSF_ColorMask) {
    SetColorMask(other.mColorMask);
  }
  if (other.mSet & kSF_StencilMode) {
    SetStencilMode(other.mStencilMode);
  }
  if (other.mSet & kSF_StencilMask) {
    SetStencilMask(other.mStencilMask);
  }
  if (other.mSet & kSF_DepthBias) {
    SetDepthBias(other.mDepthBias);
  }
  if (other.mSet & kSF_AlphaToCoverage) {
    SetAlphaToCoverage(other.mAlphaToCoverage);
  }
  if (other.mSet & kSF_RasterControl) {
    SetRasterControl(other.mRasterControl);
  }
  if (other.mSet & kSF_ScissorTest) {
    SetScissorTest(other.mScissorTest);
  }
  if (other.mSet & kSF_LineWidth) {
    SetLineWidth(other.mLineWidth);
  }
}

CGraphicsState CGraphicsState::BuildAllSetDefault() {
  return CGraphicsState(CDrawState::BuildAllSetDefault());
}

CGraphicsState::CGraphicsState() {}

CGraphicsState::CGraphicsState(const CDrawState& state) : CDrawState(state) {}

CGraphicsState::CGraphicsState(CInputStream& in) : CDrawState(in) {}

void CGraphicsState::PutTo(COutputStream& out) const { CDrawState::PutTo(out); }

void CGraphicsState::Merge(const CGraphicsState& other) { CDrawState::Merge(other); }
