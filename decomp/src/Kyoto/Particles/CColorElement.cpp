#include "Kyoto/Particles/CColorElement.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/NElementUtils.hpp"
#include "rstl/new.hpp"

using NEvaluator::CVarContext;

// They may be brighter than 1, but not less than nothing.
static inline float ClampToZero(float v) { return v <= 0.f ? 0.f : v; }

bool CCEConstant::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float r = 0.f;
  float g = 0.f;
  float b = 0.f;
  float a = 0.f;
  if (!mInput1->GetValue(ctx, frame, r) || !mInput2->GetValue(ctx, frame, g) ||
      !mInput3->GetValue(ctx, frame, b) || !mInput4->GetValue(ctx, frame, a)) {
    return false;
  }
  out = CColor4f16(ClampToZero(r), ClampToZero(g), ClampToZero(b), ClampToZero(a));
  return true;
}

bool CCEConstant::GetConstValue(CColor4f16& out) const {
  float r = 0.f;
  float g = 0.f;
  float b = 0.f;
  float a = 0.f;
  if (!mInput1->GetConstValue(r) || !mInput2->GetConstValue(g) || !mInput3->GetConstValue(b) ||
      !mInput4->GetConstValue(a)) {
    return false;
  }
  out = CColor4f16(ClampToZero(r), ClampToZero(g), ClampToZero(b), ClampToZero(a));
  return true;
}

bool CCEFastConstant::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  out = mValue;
  return true;
}

bool CCEFastConstant::GetConstValue(CColor4f16& out) const {
  out = mValue;
  return true;
}

CCEConstant1::CCEConstant1(const CColor4f16& color, uchar channel1, CElementTypeReal& value1,
                           uchar channel2, CElementTypeReal& value2, uchar channel3,
                           CElementTypeReal& value3)
: IElement_Sub3(NEvaluator::kVT_Color, NEvaluator::kET_CEConstant1, value1, value2, value3)
, mColor(color)
, mChannel1(channel1)
, mChannel2(channel2)
, mChannel3(channel3) {}

bool CCEConstant1::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float value1 = 0.f;
  float value2 = 0.f;
  float value3 = 0.f;
  mInput1->GetValue(ctx, frame, value1);
  mInput2->GetValue(ctx, frame, value2);
  mInput3->GetValue(ctx, frame, value3);
  value2 = ClampToZero(value2);
  value1 = ClampToZero(value1);
  out = mColor;
  out.SetChannel(mChannel1, value1);
  out.SetChannel(mChannel2, value2);
  out.SetChannel(mChannel3, ClampToZero(value3));
  return true;
}

bool CCEConstant1::GetConstValue(CColor4f16& out) const {
  float value1 = 0.f;
  float value2 = 0.f;
  float value3 = 0.f;
  if (!mInput1->GetConstValue(value1) || !mInput2->GetConstValue(value2) ||
      !mInput3->GetConstValue(value3)) {
    return false;
  }
  value2 = ClampToZero(value2);
  value1 = ClampToZero(value1);
  out = mColor;
  out.SetChannel(mChannel1, value1);
  out.SetChannel(mChannel2, value2);
  out.SetChannel(mChannel3, ClampToZero(value3));
  return true;
}

CCEConstant2::CCEConstant2(const CColor4f16& color, uchar channel1, CElementTypeReal& value1,
                           uchar channel2, CElementTypeReal& value2)
: IElement_Sub2(NEvaluator::kVT_Color, NEvaluator::kET_CEConstant2, value1, value2)
, mColor(color)
, mChannel1(channel1)
, mChannel2(channel2) {}

bool CCEConstant2::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float value1 = 0.f;
  float value2 = 0.f;
  mInput1->GetValue(ctx, frame, value1);
  mInput2->GetValue(ctx, frame, value2);
  value1 = ClampToZero(value1);
  out = mColor;
  out.SetChannel(mChannel1, value1);
  out.SetChannel(mChannel2, ClampToZero(value2));
  return true;
}

bool CCEConstant2::GetConstValue(CColor4f16& out) const {
  float value1 = 0.f;
  float value2 = 0.f;
  if (!mInput1->GetConstValue(value1) || !mInput2->GetConstValue(value2)) {
    return false;
  }
  value1 = ClampToZero(value1);
  out = mColor;
  out.SetChannel(mChannel1, value1);
  out.SetChannel(mChannel2, ClampToZero(value2));
  return true;
}

CCEConstant3::CCEConstant3(const CColor4f16& color, uchar channel, CElementTypeReal& value)
: IElement_Sub1(NEvaluator::kVT_Color, NEvaluator::kET_CEConstant3, value)
, mColor(color)
, mChannel(channel) {}

bool CCEConstant3::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float value = 0.f;
  mInput1->GetValue(ctx, frame, value);
  value = ClampToZero(value);
  out = mColor;
  out.SetChannel(mChannel, value);
  return true;
}

bool CCEConstant3::GetConstValue(CColor4f16& out) const {
  float value = 0.f;
  if (!mInput1->GetConstValue(value)) {
    return false;
  }
  value = ClampToZero(value);
  out = mColor;
  out.SetChannel(mChannel, value);
  return true;
}

CCEMultiply::~CCEMultiply() {
  if (!mOwnsInput1) {
    mInput1 = nullptr;
  }
  if (!mOwnsInput2) {
    mInput2 = nullptr;
  }
}

bool CCEMultiply::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  CColor4f16 a = CColor4f16::White();
  CColor4f16 b = CColor4f16::White();
  if (!mInput1->GetValue(ctx, frame, a) || !mInput2->GetValue(ctx, frame, b)) {
    return false;
  }
  out = CColor4f16::Modulate(a, b);
  return true;
}

bool CCEMultiply::GetConstValue(CColor4f16& out) const {
  CColor4f16 a = CColor4f16::White();
  CColor4f16 b = CColor4f16::White();
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CColor4f16::Modulate(a, b);
  return true;
}

bool CCEMultiply2x::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  CColor4f16 a = CColor4f16::White();
  CColor4f16 b = CColor4f16::White();
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = CParticleMath::ColorModulate2x(a, b);
  return true;
}

bool CCEMultiply2x::GetConstValue(CColor4f16& out) const {
  CColor4f16 a = CColor4f16::White();
  CColor4f16 b = CColor4f16::White();
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CParticleMath::ColorModulate2x(a, b);
  return true;
}

bool CCEAdditionalValue::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  return NElement::GetVar(ctx, mAddress, out);
}

bool CCEParentAdditionalValue::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  return NElement::GetParentVar(ctx, mAddress, mFallback, out);
}

bool CCETopmostAdditionalValue::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  return NElement::GetTopmostVar(ctx, mAddress, mFallback, out);
}

bool CCEExternalValue::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  if (const CParticleExternalData* external = ctx.mSystem->mExternalData.get()) {
    out = *reinterpret_cast< const CColor4f16* >(&external->mVars[mIndex]);
    return true;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool CCEProxyValue::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  return mInput1->GetValue(ctx, frame, out);
}

bool CCEFade::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float length;
  mInput3->GetValue(ctx, frame, length);
  const float t = (1.f / length) * float(frame);
  if (t >= 1.f) {
    mInput2->GetValue(ctx, frame, out);
  } else {
    CColor4f16 from = CColor4f16::White();
    CColor4f16 to = CColor4f16::White();
    mInput1->GetValue(ctx, frame, from);
    mInput2->GetValue(ctx, frame, to);
    out = CColor4f16::Lerp(from, to, t);
  }
  return true;
}

bool CCEFadeLifetimeConstant::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  out = CColor4f16::Lerp(mFrom, mTo, ctx.mTimes[mContext].mFraction);
  return true;
}

bool CCEFadeEnd::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float start;
  mInput3->GetValue(ctx, frame, start);
  if (float(frame) < start) {
    mInput1->GetValue(ctx, frame, out);
  } else {
    float end;
    mInput4->GetValue(ctx, frame, end);
    CColor4f16 from = CColor4f16::White();
    CColor4f16 to = CColor4f16::White();
    mInput1->GetValue(ctx, frame, from);
    mInput2->GetValue(ctx, frame, to);
    const float t = __builtin_fminf((float(frame) - start) / (end - start), 1.f);
    out = CColor4f16::Lerp(from, to, ClampToZero(t));
  }
  return true;
}

bool CCEKeepInitial::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  if (frame != 0) {
    return false;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool CCEInitialSwitch::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  if (frame == 0) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - 1, out);
}

bool CCETimeChain::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  int time;
  mInput3->GetValue(ctx, frame, time);
  if (frame < time) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - time, out);
}

bool CCEPulse::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  int onTime;
  mInput1->GetValue(ctx, frame, onTime);
  int offTime;
  mInput2->GetValue(ctx, frame, offTime);
  const IElement* input = mInput3;
  if (offTime > 0) {
    const int period = offTime + onTime + 1;
    if (frame % (period < 0 ? 1 : period) > onTime) {
      input = mInput4;
    }
  }
  input->GetValue(ctx, frame, out);
  return true;
}

CCEPulse_SupportsRandomPeriod::CCEPulse_SupportsRandomPeriod(
    CElementTypeInt& period1, CElementTypeInt& period2, CElementTypeColor& color1,
    CElementTypeColor& color2, const NEvaluator::SAddVarAddress& period,
    const NEvaluator::SAddVarAddress& start)
: IElement_Sub4(NEvaluator::kVT_Color, NEvaluator::kET_CEPulse_SupportsRandomPeriod, period1,
                period2, color1, color2)
, mPeriod(period)
, mStart(start) {}

namespace {
struct SPeriod {
  int mLength : 31;
  uint mFirst : 1;
};
} // namespace

bool CCEPulse_SupportsRandomPeriod::GetValue(const CVarContext& ctx, int frame,
                                             CColor4f16& out) const {
  SPeriod& period = ctx.Var< SPeriod >(mPeriod);
  int& start = ctx.Var< int >(mStart);
  if (frame == 0) {
    reinterpret_cast< int& >(period) = 0;
    start = 0;
  }
  if (frame - start >= period.mLength) {
    period.mFirst = !period.mFirst;
    start = frame;
    int length;
    (period.mFirst ? mInput1 : mInput2)->GetValue(ctx, frame, length);
    period.mLength = length < 2 ? 1 : length;
  }
  (period.mFirst ? mInput3 : mInput4)->GetValue(ctx, frame, out);
  return true;
}

void CCEPulse_SupportsRandomPeriod::FinalizeRef(CBuildContext& ctx) {
  mPeriod = ctx.FinalizeRef(mPeriod, 0xffff);
  mStart = ctx.FinalizeRef(mStart, 0xffff);
  IElement::FinalizeRef(ctx);
}

int CCEPulse_SupportsRandomPeriod::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                                             NEvaluator::EVarContext context,
                                             CBuildContext& ctx) const {
  IElement::GatherRef(refs, context, ctx);
  return 0;
}

CCEKeyframeEmitter::CCEKeyframeEmitter(CInputStream& in, bool loop, int end, int start)
: CElementKeyframeBase< CColor4f16 >(NEvaluator::kVT_Color, NEvaluator::kET_CEKeyframeEmitter, in)
, mLoop(loop)
, mEnd(end)
, mStart(start < end ? start : 0) {}

bool CCEKeyframeEmitter::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  out = mKeys[ctx.mTimes[NEvaluator::kVCT_System].GetAnimTime(mLoop, mStart, mEnd)];
  return true;
}

CCEKeyframeParticle::CCEKeyframeParticle(NParticle::EKeyframeTimeType timeType, CInputStream& in)
: CElementKeyframeBase< CColor4f16 >(NEvaluator::kVT_Color, NEvaluator::kET_CEKeyframeParticle, in)
, mTimeType(timeType) {}

bool CCEKeyframeParticle::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  const NEvaluator::CVarContextTime& time =
      ctx.mTimes[mTimeType == NParticle::kKTT_Line ? NEvaluator::kVCT_Line
                                                   : NEvaluator::kVCT_Particle];
  const CColor4f16* const key = &mKeys[time.mPercent];
  const CColor4f16* const next = time.mPercent == 100 ? key : key + 1;
  out = CColor4f16::Lerp(*key, *next, time.mPercentRemainder);
  return true;
}

CCEKeyframeInput::CCEKeyframeInput(CBuildContext& ctx, CInputStream& in, bool loop, int count,
                                   float loopStart, float start, float rate)
: IElement_Sub1(NEvaluator::kVT_Color, NEvaluator::kET_CEKeyframeInput, CElementTypeReal(nullptr))
, mCurve(loop, count, loopStart, start, rate)
, mKeys(in) {
  SetInput1(CParticleDataFactory::GetRealElement(ctx, in).get());
  if (mCurve.mLoopStart > mCurve.mStart + mCurve.mStep * float(mCurve.mCount - 1)) {
    mCurve.mLoopStart = start;
  }
}

CCEKeyframeInput::~CCEKeyframeInput() {}

bool CCEKeyframeInput::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float v = 0.f;
  mInput1->GetValue(ctx, frame, v);
  v = mCurve.Wrap(v);
  const int key = mCurve.GetKey(v);
  if (mCurve.IsBetween(key)) {
    out = CColor4f16::Lerp(mKeys[key], mKeys[key + 1], mCurve.GetFraction(v, key));
  } else {
    out = mKeys[key];
  }
  return true;
}

CCEKeyframeWholeSwoosh::CCEKeyframeWholeSwoosh(CInputStream& in)
: CElementKeyframeWholeSwoosh< CColor4f16 >(NEvaluator::kVT_Color,
                                            NEvaluator::kET_CEKeyframeWholeSwoosh, in) {}

template <>
bool CElementKeyframeWholeSwoosh< CColor4f16 >::GetValue(const CVarContext& ctx, int frame,
                                                         CColor4f16& out) const {
  const NEvaluator::CVarContextSwooshTime& time = *ctx.mSwooshTime;
  if (time.mPercent >= 100) {
    out = mKeys.back();
  } else {
    out = CColor4f16::Lerp(mKeys[time.mPercent], mKeys[time.mPercent + 1], time.mPercentRemainder);
  }
  return true;
}

bool CCEParticleColor::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  out = ctx.mParticle->mColor;
  return true;
}

bool CCEVectorAndRealToColor::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  CVector3f rgb = CVector3f::skZeroVector;
  float a = 1.f;
  mInput1->GetValue(ctx, frame, rgb);
  mInput2->GetValue(ctx, frame, a);
  out = CColor4f16(ClampToZero(rgb.GetX()), ClampToZero(rgb.GetY()), ClampToZero(rgb.GetZ()),
                   ClampToZero(a));
  return true;
}

bool CCEVectorAndRealToColor::GetConstValue(CColor4f16& out) const {
  CVector3f rgb = CVector3f::skZeroVector;
  float a = 1.f;
  if (!mInput1->GetConstValue(rgb) || !mInput2->GetConstValue(a)) {
    return false;
  }
  out = CColor4f16(ClampToZero(rgb.GetX()), ClampToZero(rgb.GetY()), ClampToZero(rgb.GetZ()),
                   ClampToZero(a));
  return true;
}

bool CCEModifyAlphaOnly::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  float alpha = 1.f;
  mInput1->GetValue(ctx, frame, out);
  mInput2->GetValue(ctx, frame, alpha);
  out.SetAlpha(ClampToZero(alpha));
  return true;
}

bool CCEModifyAlphaOnly::GetConstValue(CColor4f16& out) const {
  float alpha = 1.f;
  if (!mInput1->GetConstValue(out) || !mInput2->GetConstValue(alpha)) {
    return false;
  }
  out.SetAlpha(ClampToZero(alpha));
  return true;
}

template void rstl::vector< SGradientStop >::emplace_back(CInputStream&);

static inline rstl::vector< SGradientStop > ReadGradientStops(CInputStream& in) {
  rstl::vector< SGradientStop > stops;
  stops.reserve(in.ReadUint8());
  for (int i = 0; i < stops.capacity(); ++i) {
    stops.emplace_back(in);
  }
  return stops;
}

IElement* CCEGradient::LoadFromStreamOptimized(CBuildContext& ctx, CInputStream& in) {
  rstl::vector< SGradientStop > stops = ReadGradientStops(in);
  if (stops.size() == 1) {
    return NEW CCEFastConstant(stops[0].mColor);
  }
  const CElementTypeInt length = CParticleDataFactory::GetIntElement(ctx, in);
  const bool loop = in.ReadBool();
  return NEW CCEGradient(length, rstl::move(stops), loop);
}

IElement* CCEGradient::LoadFromStream(CBuildContext& ctx, CInputStream& in) {
  rstl::vector< SGradientStop > stops = ReadGradientStops(in);
  const CElementTypeInt length = CParticleDataFactory::GetIntElement(ctx, in);
  const bool loop = in.ReadBool();
  return NEW CCEGradient(length, rstl::move(stops), loop);
}

CCEGradient::~CCEGradient() {}

bool CCEGradient::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  int length;
  mInput1->GetValue(ctx, frame, length);
  length = length < 2 ? 1 : length;
  const int at = mLoop ? frame % length : (length > frame ? frame : length);
  const float time = float(at) / float(length);
  if (time < mStops.front().mTime) {
    out = mStops.front().mColor;
    return true;
  }
  if (time > mStops.back().mTime) {
    out = mStops.back().mColor;
    return true;
  }
  auto from = mStops.begin();
  for (auto to = from + 1; to != mStops.end(); ++from, ++to) {
    if (time >= from->mTime && time <= to->mTime) {
      out = CColor4f16::Lerp(from->mColor, to->mColor,
                             (time - from->mTime) / (to->mTime - from->mTime));
      return true;
    }
  }
  return false;
}

void CCEGradient::UpdateGradientStops(const rstl::vector< SGradientStop >& stops) {
  mStops = stops;
}

bool CCEInverseExposure::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  if (!mInput1->GetValue(ctx, frame, out)) {
    return false;
  }
  out = CColor4f16::ScaleRGB(out, CParticleGen::GetInverseExposure(EExposureUsage(1)));
  return true;
}

CCESelection::CCESelection(CElementTypeInt& index, int count)
: CElementArray< CColor4f16 >(NEvaluator::kVT_Color, NEvaluator::kET_CESelection, index, count) {}
