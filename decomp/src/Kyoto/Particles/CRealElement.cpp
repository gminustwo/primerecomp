#include "Kyoto/Particles/CRealElement.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CNullElement.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/NElementUtils.hpp"
#include "rstl/new.hpp"

using NEvaluator::CVarContext;

static const uint skNoiseSize = 256;

bool CREConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = mValue;
  return true;
}

bool CREAdd::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  out = a + b;
  return true;
}

bool CREAdd::GetConstValue(float& out) const {
  float a = 0.f;
  float b = 0.f;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = a + b;
    return true;
  }
  return false;
}

bool CRESubtract::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  out = a - b;
  return true;
}

bool CRESubtract::GetConstValue(float& out) const {
  float a = 0.f;
  float b = 0.f;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = a - b;
    return true;
  }
  return false;
}

bool CREMultiply::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  out = a * b;
  return true;
}

bool CREMultiply::GetConstValue(float& out) const {
  float a = 0.f;
  float b = 0.f;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = a * b;
    return true;
  }
  return false;
}

bool CREDivide::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  out = a / b;
  return true;
}

bool CREDivide::GetConstValue(float& out) const {
  float a = 0.f;
  float b = 0.f;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = a / b;
    return true;
  }
  return false;
}

bool CRENegate::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  mInput1->GetValue(ctx, frame, v);
  out = -v;
  return true;
}

bool CRENegate::GetConstValue(float& out) const {
  float v = 0.f;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = -v;
  return true;
}

bool CREReciprocal::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = FastReciprocalF(v);
  return true;
}

bool CREReciprocal::GetConstValue(float& out) const {
  float v = 0.f;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = FastReciprocalF(v);
  return true;
}

bool CREAbsoluteValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = __builtin_fabsf(v);
  return true;
}

bool CREAbsoluteValue::GetConstValue(float& out) const {
  float v = 0.f;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = __builtin_fabsf(v);
  return true;
}

bool CREMultiplyConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = mFactor * v;
  return true;
}

bool CREMultiplyConstant::GetConstValue(float& out) const {
  float v = 0.f;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = mFactor * v;
  return true;
}

bool CREMultiplyAdd::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  float factor = 0.f;
  float add = 0.f;
  if (mInput1->GetValue(ctx, frame, v) && mInput2->GetValue(ctx, frame, factor) &&
      mInput3->GetValue(ctx, frame, add)) {
    out = factor * v + add;
    return true;
  }
  return false;
}

bool CREMultiplyAdd::GetConstValue(float& out) const {
  float v = 0.f;
  float factor = 0.f;
  float add = 0.f;
  if (mInput1->GetConstValue(v) && mInput2->GetConstValue(factor) &&
      mInput3->GetConstValue(add)) {
    out = factor * v + add;
    return true;
  }
  return false;
}

bool CREMultiplyAddConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = mFactor * v + mAdd;
  return true;
}

bool CREMultiplyAddConstant::GetConstValue(float& out) const {
  float v = 0.f;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = mFactor * v + mAdd;
  return true;
}

bool CREBlendConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float t = 0.f;
  if (!mInput1->GetValue(ctx, frame, t)) {
    return false;
  }
  out = mFrom * (1.f - t) + t * mTo;
  return true;
}

bool CREBlendConstant::GetConstValue(float& out) const {
  float t = 0.f;
  if (!mInput1->GetConstValue(t)) {
    return false;
  }
  out = mFrom * (1.f - t) + t * mTo;
  return true;
}

bool CREInitialSwitch::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (frame < 1) {
    return mInput1->GetValue(ctx, 0, out);
  }
  return mInput2->GetValue(ctx, frame - 1, out);
}

bool CRETimeScale::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float scale = 0.f;
  mInput1->GetValue(ctx, frame, scale);
  out = scale * float(frame);
  return true;
}

// To -180 to 180 degrees.
static inline float NormalizeDegrees(float v) {
  if (!(__builtin_fabsf(v) <= 180.f)) {
    v = v + float(int(v * (1.f / 360.f))) * -360.f;
    v = CMath::FastFSel(v + -180.f, v + -360.f, CMath::FastFSel(-180.f - v, v + 360.f, v));
  }
  return v;
}

bool CREDegreesNormalized::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (!mInput1->GetValue(ctx, frame, out)) {
    return false;
  }
  out = NormalizeDegrees(out);
  return true;
}

bool CREDegreesNormalized::GetConstValue(float& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  out = NormalizeDegrees(out);
  return true;
}

CREDotProduct::CREDotProduct(CElementTypeVector& a, CElementTypeVector& b)
: IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REDotProduct, a, b) {}

bool CREDotProduct::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CVector3f a = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, a);
  CVector3f b = CVector3f::skZeroVector;
  mInput2->GetValue(ctx, frame, b);
  out = CVector3f::Dot(a, b);
  return true;
}

bool CREDotProduct::GetConstValue(float& out) const {
  CVector3f a = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(a)) {
    return false;
  }
  CVector3f b = CVector3f::skZeroVector;
  if (!mInput2->GetConstValue(b)) {
    return false;
  }
  out = CVector3f::Dot(a, b);
  return true;
}

bool CRERandom::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float min = 0.f;
  mInput1->GetValue(ctx, frame, min);
  float max = 0.f;
  mInput2->GetValue(ctx, frame, max);
  out = min + (max - min) * NElement::RandomFloat(ctx);
  return true;
}

bool CRERandomConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = mMin + mRange * NElement::RandomFloat(ctx);
  return true;
}

bool CREInitialRandom::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (frame != 0) {
    return false;
  }
  float min;
  mInput1->GetValue(ctx, frame, min);
  float max = 0.f;
  mInput2->GetValue(ctx, frame, max);
  out = min + (max - min) * NElement::RandomFloat(ctx);
  return true;
}

bool CREInitialRandomConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (frame != 0) {
    return false;
  }
  out = mMin + mRange * NElement::RandomFloat(ctx);
  return true;
}

bool CRETimeChain::GetValue(const CVarContext& ctx, int frame, float& out) const {
  int time = 0;
  mInput3->GetValue(ctx, frame, time);
  if (time > frame) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - time, out);
}

bool CREMin::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (!mInput1->GetValue(ctx, frame, out)) {
    return false;
  }
  float b = out;
  if (!mInput2->GetValue(ctx, frame, b)) {
    return false;
  }
  out = CMath::FastMin(out, b);
  return true;
}

bool CREMin::GetConstValue(float& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  float b = out;
  if (!mInput2->GetConstValue(b)) {
    return false;
  }
  out = CMath::FastMin(out, b);
  return true;
}

bool CREMax::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (!mInput1->GetValue(ctx, frame, out)) {
    return false;
  }
  float b = out;
  if (!mInput2->GetValue(ctx, frame, b)) {
    return false;
  }
  out = CMath::FastMax(out, b);
  return true;
}

bool CREMax::GetConstValue(float& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  float b = out;
  if (!mInput2->GetConstValue(b)) {
    return false;
  }
  out = CMath::FastMax(out, b);
  return true;
}

bool CREClamp::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (!mInput3->GetValue(ctx, frame, out)) {
    return false;
  }
  float min = 0.f;
  mInput1->GetValue(ctx, frame, min);
  float max = 0.f;
  mInput2->GetValue(ctx, frame, max);
  out = CMath::Clamp(min, out, max);
  return true;
}

bool CREClamp::GetConstValue(float& out) const {
  float min = 0.f;
  float max = 0.f;
  if (!mInput3->GetConstValue(out) || !mInput1->GetConstValue(min) ||
      !mInput2->GetConstValue(max)) {
    return false;
  }
  out = CMath::Clamp(min, out, max);
  return true;
}

bool CREClampConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (!mInput1->GetValue(ctx, frame, out)) {
    return false;
  }
  out = CMath::Clamp(mMin, out, mMax);
  return true;
}

bool CREClampConstant::GetConstValue(float& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  out = CMath::Clamp(mMin, out, mMax);
  return true;
}

bool CREPulse::GetValue(const CVarContext& ctx, int frame, float& out) const {
  int first = 0;
  mInput1->GetValue(ctx, frame, first);
  int second = 0;
  mInput2->GetValue(ctx, frame, second);
  return (frame % (second + first) < first ? mInput3 : mInput4)->GetValue(ctx, frame, out);
}

bool CRELifetimeTween::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float from = 0.f;
  mInput1->GetValue(ctx, frame, from);
  float to = 0.f;
  mInput2->GetValue(ctx, frame, to);
  out = from + ctx.mTimes[mContext].mFraction * (to - from);
  return true;
}

bool CREBlendByLifetimeConstant::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = mFrom + ctx.mTimes[mContext].mFraction * (mTo - mFrom);
  return true;
}

CREKeyframeEmitter* CREKeyframeEmitter::LoadFromStream(CInputStream& in) {
  const SKeyframeDataHeader header(in);
  return NEW CREKeyframeEmitter(in, header.mLoop, header.mCount, int(header.mLoopStart));
}

CREKeyframeEmitter::CREKeyframeEmitter(CInputStream& in, bool loop, int end, int start)
: CElementKeyframeBase< float >(NEvaluator::kVT_Real, NEvaluator::kET_REKeyframeEmitter, in)
, mLoop(loop)
, mEnd(end)
, mStart(start) {}

bool CREKeyframeEmitter::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = mKeys[ctx.mTimes[NEvaluator::kVCT_System].GetAnimTime(mLoop, mStart, mEnd)];
  return true;
}

CREKeyframeParticle* CREKeyframeParticle::LoadFromStream(CInputStream& in) {
  const SKeyframeDataHeader header(in);
  return NEW CREKeyframeParticle(header.mTimeType, in);
}

CREKeyframeParticle::CREKeyframeParticle(NParticle::EKeyframeTimeType timeType, CInputStream& in)
: CElementKeyframeBase< float >(NEvaluator::kVT_Real, NEvaluator::kET_REKeyframeParticle, in)
, mTimeType(timeType) {}

bool CREKeyframeParticle::GetValue(const CVarContext& ctx, int frame, float& out) const {
  const NEvaluator::CVarContextTime& time =
      ctx.mTimes[mTimeType == NParticle::kKTT_Line ? NEvaluator::kVCT_Line
                                                   : NEvaluator::kVCT_Particle];
  const float* const key = &mKeys[time.mPercent];
  const float* const next = time.mPercent == 100 ? key : key + 1;
  out = (1.f - time.mPercentRemainder) * *key + time.mPercentRemainder * *next;
  return true;
}

CREKeyframeInput::CREKeyframeInput(CBuildContext& ctx, CInputStream& in, bool loop, int count,
                                   float loopStart, float start, float rate)
: CElementKeyframeBase< float >(NEvaluator::kVT_Real, NEvaluator::kET_REKeyframeInput, in)
, mCurve(loop, count, loopStart, start, rate)
, mInput(CParticleDataFactory::GetRealElement(ctx, in).get()) {}

CREKeyframeInput::~CREKeyframeInput() {
  delete mInput;
  mInput = nullptr;
}

bool CREKeyframeInput::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  mInput->GetValue(ctx, frame, v);
  v = mCurve.Wrap(v);
  const int key = mCurve.GetKey(v);
  if (mCurve.IsBetween(key)) {
    const float t = mCurve.GetFraction(v, key);
    out = mKeys[key + 1] * t + mKeys[key] * (1.f - t);
  } else {
    out = mKeys[key];
  }
  return true;
}

void CREKeyframeInput::GatherInputs() {
  AddInput(mInput);
  IElement::GatherInputs();
}

bool CREKeyframeInput::SwapInput(IElement* from, IElement* to) {
  mInput = to;
  return true;
}

CREKeyframeWholeSwoosh::CREKeyframeWholeSwoosh(CInputStream& in)
: CElementKeyframeWholeSwoosh< float >(NEvaluator::kVT_Real,
                                       NEvaluator::kET_REKeyframeWholeSwoosh, in) {}

template <>
bool CElementKeyframeWholeSwoosh< float >::GetValue(const CVarContext& ctx, int frame,
                                                    float& out) const {
  const NEvaluator::CVarContextSwooshTime& time = *ctx.mSwooshTime;
  if (time.mPercent >= 100) {
    out = mKeys.back();
  } else {
    const float key = mKeys[time.mPercent];
    out = key + time.mPercentRemainder * (mKeys[time.mPercent + 1] - key);
  }
  return true;
}

bool CREAdditionalValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  return NElement::GetVar(ctx, mAddress, out);
}

bool CREParentAdditionalValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  return NElement::GetParentVar(ctx, mAddress, mFallback, out);
}

bool CRETopmostAdditionalValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  return NElement::GetTopmostVar(ctx, mAddress, mFallback, out);
}

bool CREParticleTime::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = float(frame);
  return true;
}

bool CREParticleLifetime::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = ctx.mTimes[mContext].mLifetimeReal;
  return true;
}

bool CREParticleValue_Size_LineLength::GetValue(const CVarContext& ctx, int frame,
                                                float& out) const {
  out = ctx.mParticle->mLineLengthOrSize;
  return true;
}

bool CREParticleValue_SecondarySize::GetValue(const CVarContext& ctx, int frame,
                                              float& out) const {
  out = ctx.mParticle->mSecondarySize;
  return true;
}

bool CREParticleValue_Rotation_LineWidth::GetValue(const CVarContext& ctx, int frame,
                                                   float& out) const {
  out = ctx.mParticle->mLineWidthOrRota;
  return true;
}

CREVectorComponentToReal::CREVectorComponentToReal(CElementTypeVector& a, int component)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REVectorComponentToReal, a)
, mComponent(component) {}

bool CREVectorComponentToReal::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, v);
  out = v.GetPtr()[mComponent];
  return true;
}

bool CREVectorComponentToReal::GetConstValue(float& out) const {
  CVector3f v;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = v.GetPtr()[mComponent];
  return true;
}

CREVectorMagnitude::CREVectorMagnitude(CElementTypeVector& a)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REVectorMagnitude, a) {}

bool CREVectorMagnitude::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, v);
  out = v.Magnitude();
  return true;
}

bool CREVectorMagnitude::GetConstValue(float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = v.Magnitude();
  return true;
}

bool CREConditional::GetValue(const CVarContext& ctx, int frame, float& out) const {
  bool condition = false;
  if (!mInput1->GetValue(ctx, frame, condition)) {
    return false;
  }
  return (condition ? mInput3 : mInput2)->GetValue(ctx, frame, out);
}

bool CREConditional::GetConstValue(float& out) const {
  bool condition = false;
  if (!mInput1->GetConstValue(condition)) {
    return false;
  }
  return (condition ? mInput3 : mInput2)->GetConstValue(out);
}

bool CREConditionalLessThan::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  (a < b ? mInput3 : mInput4)->GetValue(ctx, frame, out);
  return true;
}

bool CREConditionalLessThan::GetConstValue(float& out) const {
  float a = 0.f;
  float b = 0.f;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  return (a < b ? mInput3 : mInput4)->GetConstValue(out);
}

bool CREConditionalEquals::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  (__builtin_fabsf(a - b) < 0.00001f ? mInput3 : mInput4)->GetValue(ctx, frame, out);
  return true;
}

bool CREConditionalEquals::GetConstValue(float& out) const {
  float a = 0.f;
  float b = 0.f;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  return (__builtin_fabsf(a - b) < 0.00001f ? mInput3 : mInput4)->GetConstValue(out);
}

bool CREConditionalRange::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float v = 0.f;
  mInput1->GetValue(ctx, frame, v);
  float min = 0.f;
  mInput2->GetValue(ctx, frame, min);
  float max = 0.f;
  mInput3->GetValue(ctx, frame, max);
  (v > min && v < max ? mInput4 : mInput5)->GetValue(ctx, frame, out);
  return true;
}

bool CREConditionalRange::GetConstValue(float& out) const {
  float v = 0.f;
  float min = 0.f;
  float max = 0.f;
  if (!mInput1->GetConstValue(v) || !mInput2->GetConstValue(min) ||
      !mInput3->GetConstValue(max)) {
    return false;
  }
  return (v > min && v < max ? mInput4 : mInput5)->GetConstValue(out);
}

bool CREExternalValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (const CParticleExternalData* external = ctx.mSystem->mExternalData.get()) {
    out = external->mVars[mIndex];
    return true;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool MPT_CREExternalValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (const CParticleExternalData* external = ctx.mSystem->mExternalData.get()) {
    int index = 0;
    mInput1->GetValue(ctx, frame, index);
    // There are only 8, but the game goes by the GameCube games' 12.
    out = external->mVars[uint(index < 0 ? 0 : index) % 12];
    return true;
  }
  return mInput2->GetValue(ctx, frame, out);
}

bool CREProxyValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  return mInput1->GetValue(ctx, frame, out);
}

bool CREGlobalValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (mIndex != 0) {
    return false;
  }
  out = CParticleGen::GetHardwareMode() == NHardwareContext::kM_Console ? 1.f : 0.f;
  return true;
}

CREGetColorComponent::CREGetColorComponent(CElementTypeColor& a, int component)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REGetColorComponent, a)
, mComponent(component) {}

bool CREGetColorComponent::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CColor4f16 color = CColor4f16::Black();
  mInput1->GetValue(ctx, frame, color);
  out = color.GetChannel(mComponent);
  return true;
}

bool CREGetColorComponent::GetConstValue(float& out) const {
  CColor4f16 color = CColor4f16::Black();
  if (!mInput1->GetConstValue(color)) {
    return false;
  }
  out = color.GetChannel(mComponent);
  return true;
}

bool CREIntToReal::GetValue(const CVarContext& ctx, int frame, float& out) const {
  int v = 0;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = float(v);
  return true;
}

bool CREIntToReal::GetConstValue(float& out) const {
  int v = 0;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = float(v);
  return true;
}

bool CREGetTotalCreatedParticleCount::GetValue(const CVarContext& ctx, int frame,
                                               float& out) const {
  out = ctx.mSystem != nullptr ? float(ctx.mSystem->GetTotalParticlesCreated()) : 0.f;
  return true;
}

bool CREKeepInitial::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (frame != 0) {
    return false;
  }
  mInput1->GetValue(ctx, frame, out);
  return true;
}

// Up and down again with each particle made.
bool CREOscillatingSweep::GetValue(const CVarContext& ctx, int frame, float& out) const {
  const int count = ctx.mSystem->GetTotalParticlesCreated();
  int period = 0;
  mInput1->GetValue(ctx, frame, period);
  int v = count % (period * 2);
  if (v >= period) {
    v = period - 1 - v % period;
  }
  out = float(v);
  return true;
}

CRETimeOscillatingSweep::CRETimeOscillatingSweep(bool bothWays, CElementTypeInt& period,
                                                 CElementTypeInt& startPause,
                                                 CElementTypeInt& endPause)
: IElement_Sub3(NEvaluator::kVT_Real, NEvaluator::kET_RETimeOscillatingSweep, period, startPause,
                endPause)
, mBothWays(bothWays)
, mPeriod(0)
, mStartPause(0)
, mEndPause(0)
, mPause(0)
, mStep(0)
, mLastFrame(-1) {
  // There is nothing to evaluate them with yet: they have to be constants.
  const CVarContext& none = *static_cast< const CVarContext* >(nullptr);
  if (period.get() != nullptr) {
    period->GetValue(none, 0, mPeriod);
    mPeriod = mPeriod < 0 ? 0 : mPeriod;
  }
  if (startPause.get() != nullptr) {
    startPause->GetValue(none, 0, mStartPause);
  }
  if (endPause.get() != nullptr) {
    endPause->GetValue(none, 0, mEndPause);
  }
}

bool CRETimeOscillatingSweep::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (mLastFrame == frame) {
    return false;
  }
  mLastFrame = frame;
  if (mPause > 0) {
    --mPause;
    return false;
  }
  bool result;
  int v = mStep % mPeriod;
  if (v == 0) {
    const bool atEnd = (mStep / mPeriod & 1) != 0;
    mPause = atEnd ? mEndPause : mStartPause;
    (atEnd ? mInput3 : mInput2)->GetValue(ctx, mStep, mPause);
    mPause = mPause > 0 ? mPause - 1 : 0;
    result = false;
  } else {
    if (mBothWays) {
      v = mStep % (mPeriod * 2);
      if (v >= mPeriod) {
        v = mPeriod - v % mPeriod;
      }
    }
    out = float(v);
    result = true;
  }
  ++mStep;
  return result;
}

bool CREPerlinNoise1d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float x = 0.f;
  mInput1->GetValue(ctx, frame, x);
  out = CMath::Noise1d(x, skNoiseSize);
  return true;
}

bool CREPerlinNoise1d::GetConstValue(float& out) const {
  float x = 0.f;
  if (!mInput1->GetConstValue(x)) {
    return false;
  }
  out = CMath::Noise1d(x, skNoiseSize);
  return true;
}

bool CREPerlinNoise2d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float x = 0.f;
  mInput1->GetValue(ctx, frame, x);
  float y = 0.f;
  mInput2->GetValue(ctx, frame, y);
  out = CMath::Noise2d(x, y, skNoiseSize);
  return true;
}

bool CREPerlinNoise2d::GetConstValue(float& out) const {
  float x = 0.f;
  float y = 0.f;
  if (!mInput1->GetConstValue(x) || !mInput2->GetConstValue(y)) {
    return false;
  }
  out = CMath::Noise2d(x, y, skNoiseSize);
  return true;
}

CREPerlinNoise3d::CREPerlinNoise3d(CElementTypeVector& a)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoise3d, a) {}

bool CREPerlinNoise3d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, v);
  out = CMath::Noise3d(v.GetX(), v.GetY(), v.GetZ(), skNoiseSize);
  return true;
}

bool CREPerlinNoise3d::GetConstValue(float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = CMath::Noise3d(v.GetX(), v.GetY(), v.GetZ(), skNoiseSize);
  return true;
}

// The type is the three-dimensional one's, as in the game.
CREPerlinNoise4d::CREPerlinNoise4d(CElementTypeVector& a, CElementTypeReal& b)
: IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoise3d, a, b) {}

bool CREPerlinNoise4d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, v);
  float w = 0.f;
  mInput2->GetValue(ctx, frame, w);
  out = CMath::Noise4d(v.GetX(), v.GetY(), v.GetZ(), w, skNoiseSize);
  return true;
}

bool CREPerlinNoise4d::GetConstValue(float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  float w = 0.f;
  if (!mInput1->GetConstValue(v) || !mInput2->GetConstValue(w)) {
    return false;
  }
  out = CMath::Noise4d(v.GetX(), v.GetY(), v.GetZ(), w, skNoiseSize);
  return true;
}

// Several layers of noise, each with twice the scale of the one before.
template < typename TNoise >
static inline void AddOctaves(float& out, float scale, float persistence, int octaves,
                              const TNoise& noise) {
  out = 0.f;
  float strength = 1.f;
  for (int i = 0; i < octaves; ++i) {
    out += strength * noise(scale);
    scale += scale;
    strength *= persistence;
  }
}

bool CREPerlinNoiseOctave1d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float x = 0.f;
  mInput1->GetValue(ctx, frame, x);
  float scale = 1.f;
  mInput2->GetValue(ctx, frame, scale);
  float persistence = 1.f;
  mInput3->GetValue(ctx, frame, persistence);
  int octaves = 1;
  mInput4->GetValue(ctx, frame, octaves);
  AddOctaves(out, scale, persistence, octaves,
             [&](float s) { return CMath::Noise1d(x * s, skNoiseSize); });
  return true;
}

bool CREPerlinNoiseOctave1d::GetConstValue(float& out) const {
  float x = 0.f;
  float scale = 1.f;
  float persistence = 1.f;
  int octaves = 1;
  if (!mInput1->GetConstValue(x) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(persistence) || !mInput4->GetConstValue(octaves)) {
    return false;
  }
  AddOctaves(out, scale, persistence, octaves,
             [&](float s) { return CMath::Noise1d(x * s, skNoiseSize); });
  return true;
}

bool CREPerlinNoiseOctave2d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float x = 0.f;
  mInput1->GetValue(ctx, frame, x);
  float y = 0.f;
  mInput2->GetValue(ctx, frame, y);
  float scale = 1.f;
  mInput3->GetValue(ctx, frame, scale);
  float persistence = 1.f;
  mInput4->GetValue(ctx, frame, persistence);
  int octaves = 1;
  mInput5->GetValue(ctx, frame, octaves);
  AddOctaves(out, scale, persistence, octaves,
             [&](float s) { return CMath::Noise2d(x * s, s * y, skNoiseSize); });
  return true;
}

bool CREPerlinNoiseOctave2d::GetConstValue(float& out) const {
  float x;
  float y = 0.f;
  float scale = 1.f;
  float persistence = 1.f;
  int octaves = 1;
  if (!mInput1->GetConstValue(x) || !mInput2->GetConstValue(y) || !mInput3->GetConstValue(scale) ||
      !mInput4->GetConstValue(persistence) || !mInput5->GetConstValue(octaves)) {
    return false;
  }
  AddOctaves(out, scale, persistence, octaves,
             [&](float s) { return CMath::Noise2d(x * s, s * y, skNoiseSize); });
  return true;
}

CREPerlinNoiseOctave3d::CREPerlinNoiseOctave3d(CElementTypeVector& a, CElementTypeReal& b,
                                               CElementTypeReal& c, CElementTypeInt& d)
: IElement_Sub4(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoiseOctave3d, a, b, c, d) {}

bool CREPerlinNoiseOctave3d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, v);
  float scale = 1.f;
  mInput2->GetValue(ctx, frame, scale);
  float persistence = 1.f;
  mInput3->GetValue(ctx, frame, persistence);
  int octaves = 1;
  mInput4->GetValue(ctx, frame, octaves);
  AddOctaves(out, scale, persistence, octaves, [&](float s) {
    return CMath::Noise3d(v.GetX() * s, s * v.GetY(), s * v.GetZ(), skNoiseSize);
  });
  return true;
}

bool CREPerlinNoiseOctave3d::GetConstValue(float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  float scale;
  float persistence;
  int octaves = 1;
  if (!mInput1->GetConstValue(v) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(persistence) || !mInput4->GetConstValue(octaves)) {
    return false;
  }
  AddOctaves(out, scale, persistence, octaves, [&](float s) {
    return CMath::Noise3d(v.GetX() * s, s * v.GetY(), s * v.GetZ(), skNoiseSize);
  });
  return true;
}

CREPerlinNoiseOctave4d::CREPerlinNoiseOctave4d(CElementTypeVector& a, CElementTypeReal& b,
                                               CElementTypeReal& c, CElementTypeReal& d,
                                               CElementTypeInt& e)
: IElement_Sub5(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoiseOctave4d, a, b, c, d, e) {}

bool CREPerlinNoiseOctave4d::GetValue(const CVarContext& ctx, int frame, float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, v);
  float w = 0.f; // isn't scaled
  mInput2->GetValue(ctx, frame, w);
  float scale = 1.f;
  mInput3->GetValue(ctx, frame, scale);
  float persistence = 1.f;
  mInput4->GetValue(ctx, frame, persistence);
  int octaves = 1;
  mInput5->GetValue(ctx, frame, octaves);
  AddOctaves(out, scale, persistence, octaves, [&](float s) {
    return CMath::Noise4d(v.GetX() * s, s * v.GetY(), s * v.GetZ(), w, skNoiseSize);
  });
  return true;
}

bool CREPerlinNoiseOctave4d::GetConstValue(float& out) const {
  CVector3f v = CVector3f::skZeroVector;
  float w;
  float scale;
  float persistence = 1.f;
  int octaves = 1;
  if (!mInput1->GetConstValue(v) || !mInput2->GetConstValue(w) || !mInput3->GetConstValue(scale) ||
      !mInput4->GetConstValue(persistence) || !mInput5->GetConstValue(octaves)) {
    return false;
  }
  AddOctaves(out, scale, persistence, octaves, [&](float s) {
    return CMath::Noise4d(v.GetX() * s, s * v.GetY(), s * v.GetZ(), w, skNoiseSize);
  });
  return true;
}

bool CRESineWave::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float phase = 0.f;
  mInput1->GetValue(ctx, frame, phase);
  float speed;
  mInput2->GetValue(ctx, frame, speed);
  float amplitude;
  mInput3->GetValue(ctx, frame, amplitude);
  out = amplitude * CMath::FastSinR((phase + speed * float(frame)) * 0.017453292f);
  return true;
}

bool CRECosineWave::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float phase = 0.f;
  mInput1->GetValue(ctx, frame, phase);
  float speed;
  mInput2->GetValue(ctx, frame, speed);
  float amplitude;
  mInput3->GetValue(ctx, frame, amplitude);
  out = amplitude * CMath::FastCosR((phase + speed * float(frame)) * 0.017453292f);
  return true;
}

bool CEParticleExtraValue::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = *reinterpret_cast< const int* >(&ctx.mVars[NEvaluator::kVC_Particle][mPlace]);
  return true;
}

bool CEParticleExtraValue::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = ctx.mVars[NEvaluator::kVC_Particle][mPlace];
  return true;
}

bool CEParticleExtraValue::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  out = *reinterpret_cast< const CVector3f* >(&ctx.mVars[NEvaluator::kVC_Particle][mPlace]);
  return true;
}

bool CEParticleExtraValue::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  out = *reinterpret_cast< const CColor4f16* >(&ctx.mVars[NEvaluator::kVC_Particle][mPlace]);
  return true;
}

bool CEParticleExtraValue::GetValue(const CVarContext& ctx, int frame, SUVElementSet& out) const {
  out = *reinterpret_cast< const SUVElementSet* >(&ctx.mVars[NEvaluator::kVC_Particle][mPlace]);
  return true;
}

CREKeyframeMIDIBeat::CREKeyframeMIDIBeat(signed char channel, CElementTypeReal& offset, int count,
                                         float start, float rate, CInputStream& in)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REKeyframeMIDIBeat, offset)
, mChannel(channel)
, mCount(count)
, mStart(start)
, mRate(rate)
, mStep(1.f / rate)
, mKeys(in) {}

CElementTypeReal CREKeyframeMIDIBeat::LoadFromStream(CBuildContext& ctx, CInputStream& in) {
  const signed char channel = in.ReadInt8();
  CElementTypeReal offset = CParticleDataFactory::GetRealElement(ctx, in);
  const SKeyframeDataHeader header(in);
  if (header.mTimeType == NParticle::kKTT_Input) {
    return CElementTypeReal(NEW CREKeyframeMIDIBeat(channel, offset, header.mCount, header.mStart,
                                                    header.mRate, in));
  }
  return CElementTypeReal(NEW CNullElement(NEvaluator::kVT_Real));
}

bool CREKeyframeMIDIBeat::GetValue(const CVarContext& ctx, int frame, float& out) const {
  float offset = 0.f;
  mInput1->GetValue(ctx, ctx.mTimes[NEvaluator::kVCT_System].mTime, offset);
  const CActorInfoProxy* actor = ctx.GetActorInfoProxy();
  if (actor == nullptr) {
    out = 0.f;
    return true;
  }
  float time;
  bool before;
  if (!actor->GetMIDIBeatInfo(mChannel, time, before)) {
    return false;
  }
  const float v = before ? -offset - time : time - offset;
  const int key = NKeyframe::GetKey(v, mCount, mStart, mRate);
  if (key >= 0 && mCount - 1 > key) {
    const float t = NKeyframe::GetFraction(v, key, mStart, mRate, mStep);
    out = mKeys[key + 1] * t + mKeys[key] * (1.f - t);
  } else {
    out = mKeys[key];
  }
  return true;
}

bool CRESolveUsingSystemTime::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (ctx.mSystem == nullptr) {
    return false;
  }
  mInput1->GetValue(ctx, ctx.mSystem->mTime, out);
  return true;
}

bool CRESolveUsingSystemTime::GetConstValue(float& out) const {
  return mInput1->GetConstValue(out);
}

float CREDistanceFromCameraBlend::CalculateBlendValue(const CVarContext& ctx, int frame,
                                                      const CVector3f& position) const {
  float from;
  float to;
  mInput1->GetValue(ctx, frame, to);
  mInput2->GetValue(ctx, frame, from);
  if (__builtin_fabsf(to - from) < 0.00001f) {
    return 0.f;
  }
  const CTransform4f& camera = CParticleGen::GetCameraTransform(ctx);
  const float distance =
      CVector3f::Dot(position - camera.GetTranslation(), camera.GetColumn(2));
  return CMath::Clamp(0.f, (distance - from) * FastReciprocalF(to - from), 1.f);
}

bool CREDistanceFromCameraBlendParticle::GetValue(const CVarContext& ctx, int frame,
                                                  float& out) const {
  const CParticleGen& system = *ctx.mSystem;
  const bool isSwoosh = system.GetResType() == CSwooshDescription::ResType();
  const CTransform4f xf = system.GetVar< CQuaternion >(system.mDescription->mSystemRotationVar)
                              .BuildTransform4f(
                                  system.GetVar< CVector3f >(
                                      system.mDescription->mSystemTranslationVar),
                                  system.GetVar< CVector3f >(system.mDescription->mSystemScaleVar));
  // A swoosh's nodes have their place somewhere else.
  const CVector3f& position =
      isSwoosh ? *reinterpret_cast< const CVector3f* >(ctx.mParticle->mPos.GetPtr() + 1)
               : ctx.mParticle->mPos;
  out = CalculateBlendValue(ctx, frame, xf * position);
  return true;
}

bool CREDistanceFromCameraBlendSystem::GetValue(const CVarContext& ctx, int frame,
                                                float& out) const {
  const CParticleGen& system = *ctx.mSystem;
  const CVector3f offset = CVector3f::ByElementMultiply(
      system.GetVar< CVector3f >(system.mDescription->mSystemScaleVar),
      system.GetVar< CVector3f >(system.mDescription->mEmitterTranslationVar));
  const CVector3f position =
      system.GetVar< CVector3f >(system.mDescription->mSystemTranslationVar) +
      system.GetVar< CQuaternion >(system.mDescription->mSystemRotationVar).Transform(offset);
  out = CalculateBlendValue(ctx, frame, position);
  return true;
}

bool CREGPUAvailabilty::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = CParticleGen::GetGPUAvailability();
  return true;
}

CRERandomSign::CRERandomSign(CElementTypeReal& a)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_RERandomSign, a) {}

CRERandomSign::~CRERandomSign() {}

bool CRERandomSign::GetValue(const CVarContext& ctx, int frame, float& out) const {
  mInput1->GetValue(ctx, frame, out);
  out = NElement::RandomBool(ctx) ? out : -out;
  return true;
}

CREInitialRandomSign::CREInitialRandomSign(CElementTypeReal& a,
                                           const NEvaluator::SAddVarAddress& address,
                                           ushort component)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REInitialRandomSign, a)
, mAddress(address)
, mComponent(component) {}

CREInitialRandomSign::~CREInitialRandomSign() {}

void CREInitialRandomSign::FinalizeRef(CBuildContext& ctx) {
  mAddress = ctx.FinalizeRef(mAddress, mComponent);
  IElement::FinalizeRef(ctx);
}

int CREInitialRandomSign::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                                    NEvaluator::EVarContext context, CBuildContext& ctx) const {
  if (mAddress.mContext != context) {
    return -1;
  }
  if (refs.size() + 1 > refs.capacity()) {
    refs.reserve(refs.capacity() + 4);
  }
  refs.push_back(mAddress);
  return 0;
}

bool CREInitialRandomSign::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (frame == 0) {
    ctx.Var< float >(mAddress) = NElement::RandomBool(ctx) ? 1.f : -1.f;
  }
  mInput1->GetValue(ctx, frame, out);
  out = ctx.Var< float >(mAddress) * out;
  return true;
}

CREVisibilityQuery::CREVisibilityQuery()
: IElement(NEvaluator::kVT_Real, NEvaluator::kET_REVisibilityQuery) {}

CREVisibilityQuery::~CREVisibilityQuery() {}

bool CREVisibilityQuery::GetValue(const CVarContext& ctx, int frame, float& out) const {
  out = 1.f;
  if (ctx.mSystem != nullptr) {
    if (const CParticleSceneNodeProxy* node = ctx.mSystem->mNode.get()) {
      out = node->GetVisibility();
    }
  }
  return true;
}

CREInverseExposure::CREInverseExposure(CElementTypeReal& a)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REInverseExposure, a) {}

CREInverseExposure::~CREInverseExposure() {}

bool CREInverseExposure::GetValue(const CVarContext& ctx, int frame, float& out) const {
  if (!mInput1->GetValue(ctx, frame, out)) {
    return false;
  }
  out = CParticleGen::GetInverseExposure(EExposureUsage(1)) * out;
  return true;
}

CRETicksToSeconds::CRETicksToSeconds(CElementTypeInt& a)
: IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_RETicksToSeconds, a) {}

CRETicksToSeconds::~CRETicksToSeconds() {}

bool CRETicksToSeconds::GetValue(const CVarContext& ctx, int frame, float& out) const {
  int ticks = 0;
  if (!mInput1->GetValue(ctx, frame, ticks)) {
    return false;
  }
  out = float(CParticleValues::skTickPerSecondInv * double(float(ticks)));
  return true;
}

bool CRETicksToSeconds::GetConstValue(float& out) const {
  int ticks = 0;
  if (!mInput1->GetConstValue(ticks)) {
    return false;
  }
  out = float(CParticleValues::skTickPerSecondInv * double(float(ticks)));
  return true;
}

bool CREShutdownTimeRemaining::GetValue(const CVarContext& ctx, int frame, float& out) const {
  const CParticleGen& system = *ctx.mSystem;
  float remaining = 1.f;
  if (system.mDescription->mShutdownTime.mHasId && system.mShutdownTimer != -1) {
    remaining = float(system.mShutdownTimer) *
                FastReciprocalF(float(system.GetVar< int >(system.mDescription->mShutdownTime)));
  }
  out = remaining;
  return true;
}

bool CREConstant::GetConstValue(float& out) const {
  out = mValue;
  return true;
}

CRESelection::CRESelection(CElementTypeInt& index, int count)
: CElementArray< float >(NEvaluator::kVT_Real, NEvaluator::kET_RESelection, index, count) {}
