#include "Kyoto/Audio/CAudioEmitterData.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

extern "C" float tanf(float v);

// The names are guesses. How wide the emitter looks from the listener, as if on a small screen, says how many probes it gets.
static float ProbeFieldOfView() {
  static const float skAngle = CMath::Deg2Rad(60.f);
  static const float skTangent = tanf(skAngle * 0.5f);
  return skTangent;
}

void CAudioEmitterData::IncludeSphere(const CVector3f& position, float radius) {
  const float reach = (position - mPosition).Magnitude() + radius;
  if (reach > mRadius) {
    mRadius = reach;
  }
}

void CAudioEmitterData::SetPortal(const CVector3f& position) {
  const CVector3f delta = position - mPosition;
  if (delta.IsNormalizable()) {
    mPortal = SPortal(position, delta.Magnitude());
  } else {
    mPortal.clear();
  }
}

void CAudioEmitterData::ClearPortal() { mPortal.clear(); }

inline void CAudioEmitterData::SetProbeCount(int count) {
  const int old = mClear.size();
  if (count == old) {
    return;
  }
  if (old > 0 && old < count) {
    float sum = 0.f;
    for (float clear : mClear) {
      sum += clear;
    }
    mClear.resize(count, sum / float(old));
  } else {
    mClear.resize(count, 0.f);
  }
  mWeights.resize_uninitialized(count);
  if (count != 0) {
    const float weight = FastReciprocalF(float(count));
    for (float& item : mWeights) {
      item = weight;
    }
  }
}

void CAudioEmitterData::StartAreaObstruction(const CVector3f& listener) {
  const float distanceSquared = (listener - mPosition).MagSquared();
  int count = 0;
  if (!(distanceSquared <= mRadius * mRadius)) {
    mTowardsListener = CTransform4f::LookAt(mPosition, listener, CVector3f::skUpVector, 1.9073486e-06f);
    mTowardsListener.SetTranslation(mPosition);
    const float tangent = ProbeFieldOfView();
    const float size = (mRadius + mRadius) * 45.f / (CMath::SqrtF(distanceSquared) * tangent * 3.5555556f);
    if (size <= 1.f) {
      count = 1;
    } else if (size >= float(kMaxProbes)) {
      count = kMaxProbes;
    } else {
      count = int((size - 1.f) * 0.5f) * 2 + 1;
    }
  }
  SetProbeCount(count);
  mStep = 0;
  mObstructionStarted = true;
}

bool CAudioEmitterData::StepAreaObstruction() { return ++mStep < mClear.size(); }

CVector3f CAudioEmitterData::GetAreaObstructionProbe() const {
  const int last = mClear.size() - 1;
  if (last <= 0) {
    return mPosition;
  }
  const float step = mRadius * FastReciprocalF(float(last));
  const float across = step * (float(mStep * 2) - float(last));
  return mTowardsListener * CVector3f(-across, 0.f, CMath::SqrtF(mRadius * mRadius - across * across));
}

void CAudioEmitterData::SetAreaObstructionStatus(EObstructionType type) {
  if (mStep < mClear.size()) {
    mClear[mStep] = type == kOT_Obstructed ? 0.f : mWeights[mStep];
  }
}

float CAudioEmitterData::GetAreaObstruction() const {
  if (mClear.empty()) {
    return 0.f;
  }
  float sum = 0.f;
  for (float clear : mClear) {
    sum += clear;
  }
  return CMath::Clamp(0.f, 1.f - sum * sum, 1.f);
}
