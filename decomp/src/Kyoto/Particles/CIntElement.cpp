#include "Kyoto/Particles/CIntElement.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/IParticleChar.hpp"
#include "Kyoto/Particles/NElementUtils.hpp"
#include "rstl/new.hpp"

using NEvaluator::CVarContext;

bool CIEConstant::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = mValue;
  return true;
}

bool CIEAdd::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int a = 0;
  mInput1->GetValue(ctx, frame, a);
  int b = 0;
  mInput2->GetValue(ctx, frame, b);
  out = a + b;
  return true;
}

bool CIEAdd::GetConstValue(int& out) const {
  int a;
  int b;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = a + b;
    return true;
  }
  return false;
}

bool CIESubtract::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int a;
  mInput1->GetValue(ctx, frame, a);
  int b;
  mInput2->GetValue(ctx, frame, b);
  out = a - b;
  return true;
}

bool CIESubtract::GetConstValue(int& out) const {
  int a;
  int b;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = a - b;
    return true;
  }
  return false;
}

bool CIEMultiply::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int a = 0;
  int b = 0;
  if (mInput1->GetValue(ctx, frame, a) && mInput2->GetValue(ctx, frame, b)) {
    out = a * b;
    return true;
  }
  return false;
}

bool CIEMultiply::GetConstValue(int& out) const {
  int a = 0;
  int b = 0;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = a * b;
    return true;
  }
  return false;
}

bool CIEDivide::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int a = 0;
  mInput1->GetValue(ctx, frame, a);
  int b = 0;
  mInput2->GetValue(ctx, frame, b);
  out = b != 0 ? a / b : a;
  return true;
}

bool CIEDivide::GetConstValue(int& out) const {
  int a;
  int b;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = b != 0 ? a / b : a;
    return true;
  }
  return false;
}

bool CIEModulus::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int a = 0;
  int b = 0;
  if (mInput1->GetValue(ctx, frame, a) && mInput2->GetValue(ctx, frame, b)) {
    out = b != 0 ? a % b : a;
    return true;
  }
  return false;
}

bool CIEModulus::GetConstValue(int& out) const {
  int a = 0;
  int b = 0;
  if (mInput1->GetConstValue(a) && mInput2->GetConstValue(b)) {
    out = b != 0 ? a % b : a;
    return true;
  }
  return false;
}

bool CIEAbsoluteValue::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int v = 0;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = v < 0 ? -v : v;
  return true;
}

bool CIEAbsoluteValue::GetConstValue(int& out) const {
  int v = 0;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = v < 0 ? -v : v;
  return true;
}

bool CIEAdditionalValue::GetValue(const CVarContext& ctx, int frame, int& out) const {
  return NElement::GetVar(ctx, mAddress, out);
}

bool CIEParentAdditionalValue::GetValue(const CVarContext& ctx, int frame, int& out) const {
  return NElement::GetParentVar(ctx, mAddress, mFallback, out);
}

bool CIETopmostAdditionalValue::GetValue(const CVarContext& ctx, int frame, int& out) const {
  return NElement::GetTopmostVar(ctx, mAddress, mFallback, out);
}

bool CIERandom::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int min = 0;
  mInput1->GetValue(ctx, frame, min);
  int max = 0;
  mInput2->GetValue(ctx, frame, max);
  out = NElement::RandomInt(ctx, min, max);
  return true;
}

bool CIERandomConstant::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = NElement::RandomInt(ctx, mMin, mMax);
  return true;
}

bool CIERandom2::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = ctx.mRandom->Next();
  return true;
}

bool CIEImpulse::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (frame != 0) {
    out = 0;
  } else {
    mInput1->GetValue(ctx, frame, out);
  }
  return true;
}

bool CIETimescale::GetValue(const CVarContext& ctx, int frame, int& out) const {
  float scale = 0.f;
  mInput1->GetValue(ctx, frame, scale);
  out = int(scale * float(frame));
  return true;
}

bool CIEChain::GetValue(const CVarContext& ctx, int frame, int& out) const {
  const bool first = mInput1->GetValue(ctx, frame, out);
  const bool second = mInput2->GetValue(ctx, frame, out);
  return first || second;
}

bool CIEInitialRandom::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (frame != 0) {
    return false;
  }
  int min;
  mInput1->GetValue(ctx, frame, min);
  int max = 0;
  mInput2->GetValue(ctx, frame, max);
  out = NElement::RandomInt(ctx, min, max);
  return true;
}

bool CIEInitialRandomConstant::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (frame != 0) {
    return false;
  }
  out = NElement::RandomInt(ctx, mMin, mMax);
  return true;
}

bool CIETimeChain::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int time = 0;
  mInput3->GetValue(ctx, frame, time);
  if (time > frame) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - time, out);
}

bool CIEMaxConstant::GetValue(const CVarContext& ctx, int frame, int& out) const {
  mInput1->GetValue(ctx, frame, out);
  if (out < mConstant) {
    out = mConstant;
  }
  return true;
}

bool CIEMaxConstant::GetConstValue(int& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  if (out < mConstant) {
    out = mConstant;
  }
  return true;
}

bool CIEMinConstant::GetValue(const CVarContext& ctx, int frame, int& out) const {
  mInput1->GetValue(ctx, frame, out);
  if (out > mConstant) {
    out = mConstant;
  }
  return true;
}

bool CIEMinConstant::GetConstValue(int& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  if (out > mConstant) {
    out = mConstant;
  }
  return true;
}

bool CIEClamp::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (!mInput3->GetValue(ctx, frame, out)) {
    return false;
  }
  int min = 0;
  mInput1->GetValue(ctx, frame, min);
  int max = 0;
  mInput2->GetValue(ctx, frame, max);
  if (out > max) {
    out = max;
  }
  if (out < min) {
    out = min;
  }
  return true;
}

bool CIEClamp::GetConstValue(int& out) const {
  int min = 0;
  int max = 0;
  if (!mInput3->GetConstValue(out) || !mInput1->GetConstValue(min) ||
      !mInput2->GetConstValue(max)) {
    return false;
  }
  if (out > max) {
    out = max;
  }
  if (out < min) {
    out = min;
  }
  return true;
}

bool CIEClampConstant::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (!mInput1->GetValue(ctx, frame, out)) {
    return false;
  }
  out = CMath::Clamp< int >(mMin, out, mMax);
  return true;
}

bool CIEClampConstant::GetConstValue(int& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  out = CMath::Clamp< int >(mMin, out, mMax);
  return true;
}

bool CIEPulse::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int first = 0;
  mInput1->GetValue(ctx, frame, first);
  int second = 0;
  mInput2->GetValue(ctx, frame, second);
  int period = first + second + 1;
  if (period < 0) {
    period = 1;
  }
  (second > 0 && frame % period > first ? mInput4 : mInput3)->GetValue(ctx, frame, out);
  return true;
}

CIEKeyframeEmitter* CIEKeyframeEmitter::LoadFromStream(CInputStream& in) {
  const SKeyframeDataHeader header(in);
  return NEW CIEKeyframeEmitter(header, in);
}

CIEKeyframeEmitter::CIEKeyframeEmitter(const SKeyframeDataHeader& header, CInputStream& in)
: CElementKeyframeBase< int >(NEvaluator::kVT_Int, NEvaluator::kET_IEKeyframeEmitter, in)
, mTimeType(header.mTimeType)
, x2c_(header.x4_)
, mLoop(header.mLoop)
, x31_(header.x9_)
, mEnd(header.mCount)
, mStart(int(header.mLoopStart)) {}

bool CIEKeyframeEmitter::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (mTimeType == NParticle::kKTT_Emitter) {
    out = mKeys[ctx.mTimes[NEvaluator::kVCT_System].GetAnimTime(mLoop, mStart, mEnd)];
    return true;
  }
  const NEvaluator::CVarContextTime& time =
      ctx.mTimes[mTimeType == NParticle::kKTT_Line ? NEvaluator::kVCT_Line
                                                   : NEvaluator::kVCT_Particle];
  if (time.mPercent == 100) {
    out = mKeys[100];
  } else {
    out = int((1.f - time.mPercentRemainder) * float(mKeys[time.mPercent]) +
              time.mPercentRemainder * float(mKeys[time.mPercent + 1]));
  }
  return true;
}

CIEKeyframeInput::CIEKeyframeInput(CBuildContext& ctx, const SKeyframeDataHeader& header,
                                   CInputStream& in)
: CElementKeyframeBase< int >(NEvaluator::kVT_Int, NEvaluator::kET_IEKeyframeInput, in)
, mCurve(header.mLoop, header.mCount, header.mLoopStart, header.mStart, header.mRate)
, mInput(CParticleDataFactory::GetRealElement(ctx, in).get()) {}

CIEKeyframeInput::~CIEKeyframeInput() {
  delete mInput;
  mInput = nullptr;
}

void CIEKeyframeInput::GatherInputs() {
  AddInput(mInput);
  IElement::GatherInputs();
}

bool CIEKeyframeInput::SwapInput(IElement* from, IElement* to) {
  mInput = to;
  return true;
}

bool CIEKeyframeInput::GetValue(const CVarContext& ctx, int frame, int& out) const {
  float v = 0.f;
  mInput->GetValue(ctx, frame, v);
  v = mCurve.Wrap(v);
  const int key = mCurve.GetKey(v);
  if (mCurve.IsBetween(key)) {
    const float t = mCurve.GetFraction(v, key);
    out = int(t * float(mKeys[key + 1]) + (1.f - t) * float(mKeys[key]));
  } else {
    out = mKeys[key];
  }
  return true;
}

CIEKeyframeWholeSwoosh::CIEKeyframeWholeSwoosh(CInputStream& in)
: CElementKeyframeWholeSwoosh< int >(NEvaluator::kVT_Int, NEvaluator::kET_IEKeyframeWholeSwoosh,
                                     in) {}

template <>
bool CElementKeyframeWholeSwoosh< int >::GetValue(const CVarContext& ctx, int frame,
                                                  int& out) const {
  const NEvaluator::CVarContextSwooshTime& time = *ctx.mSwooshTime;
  if (time.mPercent >= 100) {
    out = mKeys.back();
  } else {
    out = int(float(mKeys[time.mPercent]) +
              time.mPercentRemainder *
                  float(mKeys[time.mPercent + 1] - mKeys[time.mPercent]));
  }
  return true;
}

bool CIERealToInt::GetValue(const CVarContext& ctx, int frame, int& out) const {
  float v = 0.f;
  mInput1->GetValue(ctx, frame, v);
  out = int(v);
  return true;
}

bool CIERealToInt::GetConstValue(int& out) const {
  float v = 0.f;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = int(v);
  return true;
}

bool CIERealToIntScaled::GetValue(const CVarContext& ctx, int frame, int& out) const {
  float v = 0.f;
  mInput1->GetValue(ctx, frame, v);
  float scale = 1.f;
  mInput2->GetValue(ctx, frame, scale);
  out = int(v * scale);
  return true;
}

bool CIERealToIntScaled::GetConstValue(int& out) const {
  float v = 0.f;
  float scale = 1.f;
  if (mInput1->GetConstValue(v) && mInput2->GetConstValue(scale)) {
    out = int(v * scale);
    return true;
  }
  return false;
}

bool CIEGetTotalCreatedParticleCount::GetValue(const CVarContext& ctx, int frame,
                                               int& out) const {
  out = ctx.mSystem != nullptr ? ctx.mSystem->GetTotalParticlesCreated() : 0;
  return true;
}

bool CIEKeepInitial::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (frame != 0) {
    return false;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool CIEInitialSwitch::GetValue(const CVarContext& ctx, int frame, int& out) const {
  if (frame == 0) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - 1, out);
}

bool CIEGetParticleCountRecursiveGeneric::GetValue(const CVarContext& ctx, int frame,
                                                   int& out) const {
  out = static_cast< const CElementGen* >(ctx.mSystem)->GetParticleCountRecursive();
  return true;
}

bool CIEEmitterTime::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = ctx.mSystem->mTime;
  return true;
}

bool CIEParticleCreationTime::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = ctx.mParticle->mStartTime;
  return true;
}

bool CIEParticleDeathTime::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = ctx.mParticle->mEndTime;
  return true;
}

bool CIEBoneIndex::GetValue(const CVarContext& ctx, int frame, int& out) const {
  const bool mirrored = mCanMirror && ctx.mSystem->mMirrored;
  int id = mirrored ? mMirroredId : mId;
  if (id == -1) {
    if (!CacheValues(ctx)) {
      return false;
    }
    id = mirrored ? mMirroredId : mId;
  }
  out = id;
  return true;
}

bool CIEBoneIndex::CacheValues(const CVarContext& ctx) const {
  const IParticleChar* character = ctx.GetAnimContext();
  if (character == nullptr) {
    return false;
  }
  mId = character->GetBoolId(mName);
  if (mId == -1) {
    mId = character->GetBoneId(mName, false);
  }
  mMirroredId = mCanMirror ? character->GetBoneId(mName, true) : mId;
  return true;
}

// Always once the time has come, whatever the inputs say.
bool CIEDeath::GetValue(const CVarContext& ctx, int frame, int& out) const {
  mInput1->GetValue(ctx, frame, out);
  int time;
  mInput2->GetValue(ctx, frame, time);
  return frame >= time;
}

bool CIEFrameIndexFromAnimationTime::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int start = 0;
  if (!mInput1->GetValue(ctx, frame, start)) {
    return false;
  }
  int count = 0;
  if (!mInput2->GetValue(ctx, frame, count)) {
    return false;
  }
  if (count == 0) {
    out = 0;
    return true;
  }
  int length = 0;
  if (!mInput3->GetValue(ctx, frame, length)) {
    return false;
  }
  if (length != 0) {
    const int index =
        int(float(frame) * float(count) * FastReciprocalF(float(length)) + float(start));
    if (mLoop) {
      const int i = index < 0 ? 0 : index;
      start = i < count ? i : i % count;
    } else {
      start = count > index ? index : count - 1;
    }
  }
  out = start;
  return true;
}

CIESecondsToTicks::CIESecondsToTicks(CElementTypeReal& a)
: IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IESecondsToTicks, a) {}

CIESecondsToTicks::~CIESecondsToTicks() {}

static inline int SecondsToTicks(float seconds) {
  return int(CParticleValues::skTickTimePrecisionInv *
             __builtin_floor(CParticleValues::skSecondsToTickPrecision * double(seconds) + 0.5));
}

bool CIESecondsToTicks::GetValue(const CVarContext& ctx, int frame, int& out) const {
  float seconds = 0.f;
  if (!mInput1->GetValue(ctx, frame, seconds)) {
    return false;
  }
  out = SecondsToTicks(seconds);
  return true;
}

bool CIESecondsToTicks::GetConstValue(int& out) const {
  float seconds = 0.f;
  if (!mInput1->GetConstValue(seconds)) {
    return false;
  }
  out = SecondsToTicks(seconds);
  return true;
}

CIEElapsedTicks::CIEElapsedTicks(NEvaluator::EVarContextTime context)
: IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEElapsedTicks), mContext(context) {}

CIEElapsedTicks::~CIEElapsedTicks() {}

bool CIEElapsedTicks::GetValue(const CVarContext& ctx, int frame, int& out) const {
  out = ctx.mTimes[mContext].mTime;
  return true;
}

bool CIEConstant::GetConstValue(int& out) const {
  out = mValue;
  return true;
}

CIESelection::CIESelection(CElementTypeInt& index, int count)
: CElementArray< int >(NEvaluator::kVT_Int, NEvaluator::kET_IESelection, index, count) {}

bool MPT_CIERandom::GetValue(const CVarContext& ctx, int frame, int& out) const {
  int min = 0;
  mInput1->GetValue(ctx, frame, min);
  int max = 0;
  mInput2->GetValue(ctx, frame, max);
  out = min > 0 ? NElement::RandomInt(ctx, min, max) : ctx.mRandom->Next();
  return true;
}

void CIEConstant::SetValue(int value) { mValue = value; }
