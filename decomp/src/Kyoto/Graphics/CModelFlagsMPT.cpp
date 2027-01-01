#include "Kyoto/Graphics/CModelFlagsMPT.hpp"

#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"

// Opaque ones are drawn first, the blended ones later, and those that nobody can see not at all.
inline void CModelFlagsMPT::UpdateRenderPasses() {
  mRenderPasses = 2;
  switch (mTrans) {
  case kT_AlphaBlended:
    mRenderPasses = mColor.GetAlpha() > 0.f ? 3 : 0;
    break;
  case kT_Additive:
  case kT_AdditiveRGB:
    if ((mColor.GetRed() > 0.f || mColor.GetGreen() > 0.f || mColor.GetBlue() > 0.f) && mColor.GetAlpha() > 0.f) {
      mRenderPasses = 3;
    } else {
      mRenderPasses = 0;
    }
    break;
  default:
    break;
  }
}

inline CModelFlagsMPT CModelFlagsMPT::WithFlag(EModelFlagMPT flag, bool on) const {
  TFlags flags = mFlags;
  flags.Set(flag, on);
  return CModelFlagsMPT(*this, flags);
}

CModelFlagsMPT::CModelFlagsMPT(ETrans trans, float alpha)
: mTrans(trans), mFlags(skDefaultFlags), mRenderPasses(0), mColor(1.f, 1.f, 1.f, alpha), mStencil() {
  UpdateRenderPasses();
}

CModelFlagsMPT::CModelFlagsMPT(ETrans trans, const CColor4f& color)
: mTrans(trans), mFlags(skDefaultFlags), mRenderPasses(0), mColor(color), mStencil() {
  UpdateRenderPasses();
}

CModelFlagsMPT::CModelFlagsMPT(const CModelFlagsMPT& other, TFlags flags)
: mTrans(other.mTrans)
, mFlags(flags)
, mRenderPasses(0)
, mColor(other.mColor)
, mStencil{other.mStencil[0], other.mStencil[1]} {
  UpdateRenderPasses();
}

CModelFlagsMPT::CModelFlagsMPT(const CModelFlagsMPT& other, ETrans trans, const CColor4f& color)
: mTrans(trans)
, mFlags(other.mFlags)
, mRenderPasses(0)
, mColor(color)
, mStencil{other.mStencil[0], other.mStencil[1]} {
  UpdateRenderPasses();
}

CModelFlagsMPT CModelFlagsMPT::AlphaBlended(float alpha) { return CModelFlagsMPT(kT_AlphaBlended, alpha); }

CModelFlagsMPT CModelFlagsMPT::AlphaBlended(const CColor4f& color) { return CModelFlagsMPT(kT_AlphaBlended, color); }

CModelFlagsMPT CModelFlagsMPT::Additive(float alpha) { return CModelFlagsMPT(kT_Additive, alpha); }

CModelFlagsMPT CModelFlagsMPT::Additive(const CColor4f& color) { return CModelFlagsMPT(kT_Additive, color); }

CModelFlagsMPT CModelFlagsMPT::AdditiveRGB(const CColor4f& color) { return CModelFlagsMPT(kT_AdditiveRGB, color); }

CModelFlagsMPT CModelFlagsMPT::ColorModulate(const CColor4f& color) { return CModelFlagsMPT(kT_Modulate, color); }

CModelFlagsMPT CModelFlagsMPT::ColorModulateIncan(const CColor4f& color) {
  return CModelFlagsMPT(kT_ModulateIncan, color);
}

CModelFlagsMPT CModelFlagsMPT::ColorAdd(const CColor4f& color) { return CModelFlagsMPT(kT_Add, color); }

CModelFlagsMPT CModelFlagsMPT::ColorDarken(float alpha) {
  return CModelFlagsMPT(kT_Darken, CColor4f(alpha, alpha, alpha, 1.f));
}

CModelFlagsMPT CModelFlagsMPT::Normal() { return CModelFlagsMPT(kT_Opaque, 1.f); }

CModelFlagsMPT CModelFlagsMPT::DepthCompareUpdate(bool compare, bool update) const {
  TFlags flags = mFlags;
  flags.Set(kMF_DepthCompare, compare);
  flags.Set(kMF_DepthUpdate, update);
  return CModelFlagsMPT(*this, flags);
}

CModelFlagsMPT CModelFlagsMPT::DepthBackwards() const { return WithFlag(kMF_DepthBackwards, true); }

CModelFlagsMPT CModelFlagsMPT::DepthEqualFail() const { return WithFlag(kMF_DepthEqualFail, true); }

CModelFlagsMPT CModelFlagsMPT::NoDepthCompare() const { return WithFlag(kMF_DepthCompare, false); }

CModelFlagsMPT CModelFlagsMPT::SetWriteZBufferBeforeRender(bool a, bool b) const {
  TFlags flags = mFlags;
  flags.Set(kMF_WriteZBufferFirst, a);
  flags.Set(kMF_WriteZBufferFirst2, b);
  return CModelFlagsMPT(*this, flags);
}

CModelFlagsMPT CModelFlagsMPT::DrawUnsortedOnly(bool only) const { return WithFlag(kMF_UnsortedOnly, only); }

CModelFlagsMPT CModelFlagsMPT::CullModeOff() const { return WithFlag(kMF_CullModeOff, true); }

CModelFlagsMPT CModelFlagsMPT::WithOtherFlags(TFlags flags) const {
  return CModelFlagsMPT(*this, TFlags(mFlags.GetBits() | flags.GetBits()));
}

CModelFlagsMPT CModelFlagsMPT::WithColorModulate(const CColor4f& color) const {
  return CModelFlagsMPT(*this, kT_Modulate, color);
}

CModelFlagsMPT CModelFlagsMPT::WithColorModulateIncan(const CColor4f& color) const {
  return CModelFlagsMPT(*this, kT_ModulateIncan, color);
}

CModelFlagsMPT CModelFlagsMPT::WithColorAdd(const CColor4f& color) const {
  return CModelFlagsMPT(*this, kT_Add, color);
}

CModelFlagsMPT CModelFlagsMPT::WithColorDarken(float alpha) const {
  return CModelFlagsMPT(*this, kT_Darken, CColor4f(alpha, alpha, alpha, 1.f));
}

CModelFlagsMPT CModelFlagsMPT::WithAlphaBlended(float alpha) const {
  return CModelFlagsMPT(*this, kT_AlphaBlended, CColor4f(1.f, 1.f, 1.f, alpha));
}

CModelFlagsMPT CModelFlagsMPT::WithAlphaBlended(const CColor4f& color) const {
  return CModelFlagsMPT(*this, kT_AlphaBlended, color);
}

CModelFlagsMPT CModelFlagsMPT::WithNewColor(const CColor4f& color) const {
  return CModelFlagsMPT(*this, mTrans, color);
}

CModelFlagsMPT CModelFlagsMPT::WithStencilWrite(uchar a, uchar b) const {
  CModelFlagsMPT result = WithFlag(kMF_StencilWrite, true);
  result.mStencil[0] = a;
  result.mStencil[1] = b;
  return result;
}

CModelFlagsMPT::ETrans CModelFlagsMPT::GetTrans() const { return mTrans; }

const CColor4f& CModelFlagsMPT::GetColor() const { return mColor; }

CModelFlagsMPT::TFlags CModelFlagsMPT::GetOtherFlags() const { return mFlags; }

CModelRenderState CModelFlagsMPT::CreateModelRenderState(const CModelRenderState& state,
                                                         const CSceneRenderContext& context) const {
  CModelRenderState result = state;
  switch (mTrans) {
  case kT_Modulate:
  case kT_AlphaBlended:
  case kT_Additive:
    result.mColor = mColor;
    result.mOverrides |= CModelRenderState::kOM_Color;
    break;
  case kT_ModulateIncan:
    if (mColor.GetRed() != 1.f || mColor.GetGreen() != 1.f || mColor.GetBlue() != 1.f) {
      result.x28_ = mColor;
      result.mOverrides |= CModelRenderState::kOM_White28;
    }
    break;
  case kT_Add:
    if (mColor.GetRed() > 0.f || mColor.GetGreen() > 0.f || mColor.GetBlue() > 0.f) {
      result.mAdded = CColor4f(mColor.GetRed(), mColor.GetGreen(), mColor.GetBlue(), 1.f);
      result.mOverrides |= CModelRenderState::kOM_Added;
    }
    break;
  case kT_AdditiveRGB:
    result.x18_ = mColor;
    result.mOverrides |= CModelRenderState::kOM_Black18;
    break;
  default:
    break;
  }
  if (!mFlags.Has(kMF_DepthCompare)) {
    result.x4_ = 1;
  } else if (mFlags.Has(kMF_DepthBackwards)) {
    result.x4_ = mFlags.Has(kMF_DepthEqualFail) ? 7 : 6;
  } else {
    result.x4_ = mFlags.Has(kMF_DepthEqualFail) ? 3 : 4;
  }
  if (!mFlags.Has(kMF_DepthUpdate)) {
    result.mOverrides |= CModelRenderState::kOM_NoDepthWrite;
  }
  const EExposureUsage usage = context.mPass != 1 ? kEU_Auto : kEU_Static;
  if (mFlags.Has(kMF_Unknown12)) {
    result.mColor = CColor4f::ScaleRGB(result.mColor, context.mTonemapParams.GetInverseExposure(usage));
    result.mOverrides |= CModelRenderState::kOM_Color;
  }
  if (mFlags.Has(kMF_Unknown13)) {
    result.x28_ = CColor4f::ScaleRGB(result.x28_, context.mTonemapParams.GetInverseExposure(usage));
    result.mOverrides |= CModelRenderState::kOM_White28;
  }
  if (mFlags.Has(kMF_Unknown15)) {
    result.x28_ = CColor4f::ScaleRGB(result.x28_, context.mTonemapParams.GetInverseExposure(usage));
    result.mOverrides |= CModelRenderState::kOM_White28;
  }
  if (mFlags.Has(kMF_Unknown14)) {
    result.mAdded = CColor4f::ScaleRGB(result.mAdded, context.mTonemapParams.GetInverseExposure(usage));
    result.mOverrides |= CModelRenderState::kOM_Added;
  }
  if (mFlags.Has(kMF_WriteZBufferFirst)) {
    result.mOverrides |= CModelRenderState::kOM_UnsortedDepthFirst | CModelRenderState::kOM_ForceSorted;
  }
  if (mFlags.Has(kMF_WriteZBufferFirst2)) {
    result.mOverrides |= CModelRenderState::kOM_SortedDepthFirst;
  }
  if ((mRenderPasses & 1) != 0) {
    result.mOverrides |= CModelRenderState::kOM_ForceSorted;
  }
  return result;
}

CGraphicsState CModelFlagsMPT::CreateGraphicsState(const CSceneRenderContext& context) const {
  CGraphicsState state;
  if (mTrans == kT_Additive || mTrans == kT_AdditiveRGB) {
    state.SetBlendMode(SBlendModeState(EBlendMode(6)));
  } else if (mTrans == kT_AlphaBlended) {
    state.SetBlendMode(SBlendModeState(EBlendMode(2)));
  }
  if (mFlags.Has(kMF_CullBack)) {
    state.SetCullMode(kCM_Back);
  }
  if (mFlags.Has(kMF_CullModeOff)) {
    state.SetCullMode(kCM_None);
  }
  ECompareFunction compare = ECompareFunction(1);
  if (mFlags.Has(kMF_DepthCompare)) {
    if (mFlags.Has(kMF_DepthBackwards)) {
      compare = ECompareFunction(mFlags.Has(kMF_DepthEqualFail) ? 7 : 6);
    } else {
      compare = ECompareFunction(mFlags.Has(kMF_DepthEqualFail) ? 3 : 4);
    }
  }
  state.SetDepthMode(
      SDepthModeState(EDepthTestEnabled(1), compare, EDepthWriteEnabled(mFlags.Has(kMF_DepthUpdate))));
  const SStencilModeState stencil(context.mPass == 0 && mFlags.Has(kMF_DepthUpdate) && mFlags.Has(kMF_StencilWrite)
                                      ? kStM_Mode1
                                      : kStM_Off);
  state.SetStencilMode(stencil);
  if (stencil.mTest != kSTE_Disabled) {
    state.SetStencilMask(SStencilReadWriteMask(mStencil[0], mStencil[1], mStencil[1]));
  }
  return state;
}

bool CModelFlagsMPT::ShouldRender() const { return (mRenderPasses & 2) != 0; }

bool CModelFlagsMPT::CanRenderUnsorted() const { return (mRenderPasses & 3) == 2; }
