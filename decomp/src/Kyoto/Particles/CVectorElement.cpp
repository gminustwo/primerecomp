#include "Kyoto/Particles/CVectorElement.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CCoordsExt.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Math/SinCos.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CNullElement.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CVectorFieldElement.hpp"
#include "Kyoto/Particles/IParticleChar.hpp"
#include "Kyoto/Particles/NElementUtils.hpp"
#include "libm.h"

using NEvaluator::CVarContext;

static const float skDegreesToRadians = 0.017453292f;
static const float skTwoPi = 6.2831855f;
static const uint skNoiseSize = 256;
static const float skNoiseStep = 1e-05f;

bool CVEConstant::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float* const v = const_cast< float* >(out.GetPtr());
  mInput1->GetValue(ctx, frame, v[0]);
  mInput2->GetValue(ctx, frame, v[1]);
  mInput3->GetValue(ctx, frame, v[2]);
  return true;
}

bool CVEConstant::GetConstValue(CVector3f& out) const {
  float x;
  float y;
  float z;
  if (!mInput1->GetConstValue(x) || !mInput2->GetConstValue(y) || !mInput3->GetConstValue(z)) {
    return false;
  }
  out = CVector3f(x, y, z);
  return true;
}

bool CVEConstant::ResolveInitialOnlyConflict() {
  return mInput1->GetIsInitialOnly() && mInput2->GetIsInitialOnly() && mInput3->GetIsInitialOnly();
}

bool CVERealToVector::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float v = 0.f;
  mInput1->GetValue(ctx, frame, v);
  out = CVector3f(v, v, v);
  return true;
}

bool CVERealToVector::GetConstValue(CVector3f& out) const {
  float v = 0.f;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = CVector3f(v, v, v);
  return true;
}

bool CVEFastConstant::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  out = mValue;
  return true;
}

bool CVEFastConstant::GetConstValue(CVector3f& out) const {
  out = mValue;
  return true;
}

bool CVEAdd::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = a + b;
  return true;
}

bool CVEAdd::GetConstValue(CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = a + b;
  return true;
}

bool CVESubtract::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = a - b;
  return true;
}

bool CVESubtract::GetConstValue(CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = a - b;
  return true;
}

bool CVEMultiply::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = CVector3f::ByElementMultiply(a, b);
  return true;
}

bool CVEMultiply::GetConstValue(CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CVector3f::ByElementMultiply(a, b);
  return true;
}

bool CVEAbsoluteValue::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  if (!mInput1->GetValue(ctx, frame, a)) {
    return false;
  }
  out = CVector3f(__builtin_fabsf(a.GetX()), __builtin_fabsf(a.GetY()), __builtin_fabsf(a.GetZ()));
  return true;
}

bool CVEAbsoluteValue::GetConstValue(CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(a)) {
    return false;
  }
  out = CVector3f(__builtin_fabsf(a.GetX()), __builtin_fabsf(a.GetY()), __builtin_fabsf(a.GetZ()));
  return true;
}

bool CVEScale::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  float scale = 0.f;
  if (!mInput1->GetValue(ctx, frame, a) || !mInput2->GetValue(ctx, frame, scale)) {
    return false;
  }
  out = a * scale;
  return true;
}

bool CVEScale::GetConstValue(CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  float scale = 0.f;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(scale)) {
    return false;
  }
  out = a * scale;
  return true;
}

bool CVEReciprocal::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f a;
  if (!mInput1->GetValue(ctx, frame, a)) {
    return false;
  }
  out = CVector3f(FastReciprocalF(a.GetX()), FastReciprocalF(a.GetY()), FastReciprocalF(a.GetZ()));
  return true;
}

bool CVEReciprocal::GetConstValue(CVector3f& out) const {
  CVector3f a;
  if (!mInput1->GetConstValue(a)) {
    return false;
  }
  out = CVector3f(FastReciprocalF(a.GetX()), FastReciprocalF(a.GetY()), FastReciprocalF(a.GetZ()));
  return true;
}

static inline void NormalizeIfLong(CVector3f& v) {
  const float length = v.Magnitude();
  if (length > CVector3f::skMinNormalizableMagnitude) {
    v = v * (1.f / length);
  }
}

bool CVENormalizeVector::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  mInput1->GetValue(ctx, frame, out);
  NormalizeIfLong(out);
  return true;
}

bool CVENormalizeVector::GetConstValue(CVector3f& out) const {
  if (!mInput1->GetConstValue(out)) {
    return false;
  }
  NormalizeIfLong(out);
  return true;
}

bool CVECross::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  if (!mInput1->GetValue(ctx, frame, a) || !mInput2->GetValue(ctx, frame, b)) {
    return false;
  }
  out = CVector3f::Cross(a, b);
  return true;
}

bool CVECross::GetConstValue(CVector3f& out) const {
  CVector3f a = CVector3f::skZeroVector;
  CVector3f b = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CVector3f::Cross(a, b);
  return true;
}

bool CVEKeepInitial::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  if (frame != 0) {
    return false;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool CVEInitialSwitch::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  if (frame == 0) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - 1, out);
}

bool CVETimeChain::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  int time;
  mInput3->GetValue(ctx, frame, time);
  if (frame < time) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - time, out);
}

bool CVERandomVector::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float length = 1.f;
  mInput1->GetValue(ctx, frame, length);
  CVector3f v;
  ctx.mRandom->GetVector3f(&v);
  v = CVector3f(v.GetX() + v.GetX() - 1.f, v.GetY() + v.GetY() - 1.f, v.GetZ() + v.GetZ() - 1.f);
  out = v * (length * FastInvSqrtF(v.MagSquared()));
  return true;
}

// Two directions around a vector that aren't along it.
static inline CVector3f GetXAxis(const CVector3f& v, float x) {
  return CVector3f::Cross(v, x > 0.8f ? CVector3f(0.f, 1.f, 0.f) : CVector3f(1.f, 0.f, 0.f));
}

CVECone::CVECone(const CVector3f& direction, CElementTypeReal& radius)
: IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VECone, radius)
, mDirection(direction)
, mXAxis(GetXAxis(direction, direction.GetX()))
, mYAxis(CVector3f::Cross(direction, mXAxis)) {}

// Somewhere in a circle.
static inline CVector2f GetPlaceInCircle(const CVarContext& ctx, float radius) {
  float x, y;
  CVector2f random(0.f, 0.f);
  do {
    ctx.mRandom->GetVector2f(&random);
    x = (radius + radius) * (random.GetX() - 0.5f);
    y = (radius + radius) * (random.GetY() - 0.5f);
  } while (x * x + y * y > 1.f);
  return CVector2f(x, y);
}

bool CVECone::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float radius;
  mInput1->GetValue(ctx, frame, radius);
  radius = CMath::FastMin(1.f, radius);
  const CVector2f place = GetPlaceInCircle(ctx, radius);
  out = mXAxis * place.GetX() + mDirection + mYAxis * place.GetY();
  return true;
}

MPT_CVECone::MPT_CVECone(CElementTypeVector& direction, CElementTypeReal& radius)
: IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_MPT_CVECone, direction, radius)
, mMutex(CMutex::kR_Yes)
, mXAxis(CVector3f::skZeroVector)
, mYAxis(CVector3f::skZeroVector)
, mHasAxes(false) {}

MPT_CVECone::~MPT_CVECone() {}

bool MPT_CVECone::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  if (frame == 0 && !mHasAxes) {
    mMutex.Lock();
    if (!mHasAxes) {
      CVector3f direction = CVector3f::skZeroVector;
      mInput1->GetValue(ctx, 0, direction);
      const CVector3f normalized = direction.AsNormalized();
      mHasAxes = true;
      mXAxis = GetXAxis(direction, normalized.GetX());
      mYAxis = CVector3f::Cross(normalized, mXAxis);
    }
    mMutex.Unlock();
  }
  CVector3f direction = CVector3f::skZeroVector;
  float radius = 0.f;
  mInput1->GetValue(ctx, frame, direction);
  mInput2->GetValue(ctx, frame, radius);
  if (radius > 1.f) {
    radius = 1.f;
  }
  const CVector2f place = GetPlaceInCircle(ctx, radius);
  out = mXAxis * place.GetX() + direction + mYAxis * place.GetY();
  return true;
}

// From a direction's angles, both from the game's quick sine.
bool CVEAngleCone::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CQuaternion rotation = CQuaternion::sNoRotation;
  mInput1->GetValue(ctx, frame, rotation);
  float xSize = 0.f;
  mInput2->GetValue(ctx, frame, xSize);
  float ySize = 0.f;
  mInput3->GetValue(ctx, frame, ySize);
  float length = 0.f;
  mInput4->GetValue(ctx, frame, length);
  CVector2f random(0.f, 0.f);
  ctx.mRandom->GetVector2f(&random);
  const float pitch = WrapAngleF((xSize * 0.5f - xSize * random.GetX() + 0.f) * skDegreesToRadians);
  const float yaw = WrapAngleF((ySize * 0.5f - ySize * random.GetY() + 0.f) * skDegreesToRadians);
  const float cosPitch = RoughCosF(pitch);
  out = rotation.Transform(
            CVector3f(RoughSinF(yaw) * cosPitch, -RoughSinF(pitch), RoughCosF(yaw) * cosPitch)) *
        length;
  return true;
}

// Around Z, by the angle's cosine.
static inline CVector3f GetConeDirection(float cosAngle, float around) {
  const float s = FastSqrtF(1.f - cosAngle * cosAngle);
  return CVector3f(s * RoughCosF(around), s * RoughSinF(around), cosAngle);
}

bool CVEAngleConeMinMax::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CQuaternion rotation = CQuaternion::sNoRotation;
  float minAngle = 0.f;
  float maxAngle = 0.f;
  float length = 0.f;
  mInput1->GetValue(ctx, frame, rotation);
  mInput2->GetValue(ctx, frame, minAngle);
  mInput3->GetValue(ctx, frame, maxAngle);
  mInput4->GetValue(ctx, frame, length);
  const float cosMin = CMath::FastCosR(minAngle * skDegreesToRadians);
  const float cosMax = CMath::FastCosR(maxAngle * skDegreesToRadians);
  const float cosAngle = cosMin + (cosMax - cosMin) * NElement::RandomFloat(ctx);
  const float around = NElement::RandomFloat(ctx) * skTwoPi - CMath::skPi;
  out = rotation.Transform(GetConeDirection(cosAngle, around)) * length;
  return true;
}

// Up to so much more or less.
static inline float GetVariance(const CVarContext& ctx, float variance) {
  return (variance + variance) * NElement::RandomFloat(ctx) - variance;
}

bool CVEAngleConeMinMaxWithVariance::GetValue(const CVarContext& ctx, int frame,
                                              CVector3f& out) const {
  CQuaternion rotation = CQuaternion::sNoRotation;
  float minAngle = 0.f;
  float maxAngle = 0.f;
  float length = 0.f;
  int angleSections = mSections.mCounts[0];
  float angleVariance = 0.f;
  int aroundSections = mSections.mCounts[1];
  float aroundVariance = 0.f;
  mInput1->GetValue(ctx, frame, rotation);
  mInput2->GetValue(ctx, frame, minAngle);
  mInput3->GetValue(ctx, frame, maxAngle);
  mInput4->GetValue(ctx, frame, length);
  if (angleSections == 0) {
    mInput5->GetValue(ctx, frame, angleSections);
  }
  mInput6->GetValue(ctx, frame, angleVariance);
  if (aroundSections == 0) {
    mInput7->GetValue(ctx, frame, aroundSections);
  }
  mInput8->GetValue(ctx, frame, aroundVariance);
  angleSections = angleSections < 2 ? 1 : angleSections;
  aroundSections = aroundSections < 2 ? 1 : aroundSections;
  int index;
  if (mSections.mShuffler.mUsed.mHasId) {
    index = mSections.mShuffler.NextIndex(ctx);
  } else {
    index = ctx.mSystem->GetTotalParticlesCreated() % (aroundSections * angleSections);
  }
  const int around = index / angleSections;
  const int angle = index % angleSections;
  const float cosMin = CMath::FastCosR(minAngle * skDegreesToRadians);
  const float cosMax = CMath::FastCosR(maxAngle * skDegreesToRadians);
  const float cosStep = (cosMax - cosMin) / float(angleSections);
  const float cosHalf = cosStep * 0.5f;
  const float cosAngle =
      cosHalf + (cosMin + cosStep * float(angle)) + GetVariance(ctx, angleVariance * cosHalf);
  const float aroundStep = skTwoPi / float(aroundSections);
  const float aroundHalf = aroundStep * 0.5f;
  const float aroundAngle = aroundStep * float(around) + aroundHalf +
                            GetVariance(ctx, aroundVariance * aroundHalf) - CMath::skPi;
  out = rotation.Transform(GetConeDirection(cosAngle, aroundAngle)) * length;
  return true;
}

void CVEAngleConeMinMaxWithVariance::FinalizeRef(CBuildContext& ctx) {
  if (mSections.mShuffler.mUsed.mHasId) {
    mSections.mShuffler.mUsed = ctx.FinalizeRef(mSections.mShuffler.mUsed, 0xffff);
  }
  IElement::FinalizeRef(ctx);
}

bool CVEAngleConeMinMaxWithVariance::Compile(CBuildContext& ctx, IElement* parent) {
  switch (mSections.mDimensions) {
  case 1:
    mSections.Compile1d(ctx);
    break;
  case 2:
    mSections.Compile2d(ctx);
    break;
  }
  return true;
}

bool CVEAngleCone_Deprecated::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float xAngle = 0.f;
  mInput1->GetValue(ctx, frame, xAngle);
  float yAngle = 0.f;
  mInput2->GetValue(ctx, frame, yAngle);
  float xSize = 0.f;
  mInput3->GetValue(ctx, frame, xSize);
  float ySize = 0.f;
  mInput4->GetValue(ctx, frame, ySize);
  float length = 0.f;
  mInput5->GetValue(ctx, frame, length);
  CVector2f random(0.f, 0.f);
  ctx.mRandom->GetVector2f(&random);
  const float pitch =
      WrapAngleF((xAngle + (xSize * 0.5f - xSize * random.GetX())) * skDegreesToRadians);
  const float yaw =
      WrapAngleF((yAngle + (ySize * 0.5f - ySize * random.GetY())) * skDegreesToRadians);
  const float cosPitch = RoughCosF(pitch);
  out = CVector3f(length * (RoughSinF(yaw) * cosPitch), length * (RoughCosF(yaw) * cosPitch),
                  RoughSinF(pitch) * length);
  return true;
}

bool MPT_CVEAngleCone::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float xAngle = 0.f;
  mInput1->GetValue(ctx, frame, xAngle);
  float yAngle = 0.f;
  mInput2->GetValue(ctx, frame, yAngle);
  float xSize = 0.f;
  mInput3->GetValue(ctx, frame, xSize);
  float ySize = 0.f;
  mInput4->GetValue(ctx, frame, ySize);
  float length = 0.f;
  mInput5->GetValue(ctx, frame, length);
  CVector2f random(0.f, 0.f);
  ctx.mRandom->GetVector2f(&random);
  const float pitch =
      WrapAngleF((xAngle + (xSize * 0.5f - xSize * random.GetX())) * skDegreesToRadians);
  const float yaw =
      WrapAngleF((yAngle + (ySize * 0.5f - ySize * random.GetY())) * skDegreesToRadians);
  const float cosPitch = RoughCosF(pitch);
  out = CVector3f(length * (cosPitch * -RoughSinF(yaw)), RoughSinF(pitch) * length,
                  length * (RoughCosF(yaw) * cosPitch));
  return true;
}

bool CVERotateVector::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CQuaternion rotation = CQuaternion::sNoRotation;
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, rotation);
  mInput2->GetValue(ctx, frame, v);
  out = rotation.Transform(v);
  return true;
}

bool CVERotateVector::GetConstValue(CVector3f& out) const {
  CQuaternion rotation = CQuaternion::sNoRotation;
  CVector3f v = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(rotation) || !mInput2->GetConstValue(v)) {
    return false;
  }
  out = rotation.Transform(v);
  return true;
}

bool CVEInvRotateVector::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CQuaternion rotation = CQuaternion::sNoRotation;
  CVector3f v = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, rotation);
  mInput2->GetValue(ctx, frame, v);
  out = rotation.TransformInv(v);
  return true;
}

bool CVEInvRotateVector::GetConstValue(CVector3f& out) const {
  CQuaternion rotation = CQuaternion::sNoRotation;
  CVector3f v = CVector3f::skZeroVector;
  if (!mInput1->GetConstValue(rotation) || !mInput2->GetConstValue(v)) {
    return false;
  }
  out = rotation.TransformInv(v);
  return true;
}

CVECircle::CVECircle(CElementTypeVector& center, const CVector3f& normal,
                     CElementTypeReal& startAngle, CElementTypeReal& speed,
                     CElementTypeReal& radius)
: IElement_Sub4(NEvaluator::kVT_Vector, NEvaluator::kET_VECircle, center, startAngle, speed,
                radius) {
  const CVector3f axis = normal.AsNormalized();
  mXAxis = GetXAxis(axis, axis.GetX());
  mYAxis = CVector3f::Cross(axis, mXAxis);
}

bool CVECircle::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f center = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, center);
  float start = 0.f;
  mInput2->GetValue(ctx, frame, start);
  float speed = 0.f;
  mInput3->GetValue(ctx, frame, speed);
  float radius = 0.f;
  mInput4->GetValue(ctx, frame, radius);
  const float angle = WrapAngleF((speed * float(frame) + start) * skDegreesToRadians);
  out = center + mXAxis * radius * RoughCosF(angle) + mYAxis * radius * RoughSinF(angle);
  return true;
}

CVECircleWithVariance::CVECircleWithVariance(CElementTypeVector& center, const CVector3f& normal,
                                             CElementTypeReal& startAngle,
                                             CElementTypeInt& sections, CElementTypeReal& variance,
                                             CElementTypeReal& radius)
: IElement_Sub5(NEvaluator::kVT_Vector, NEvaluator::kET_VECircleWithVariance, center, startAngle,
                sections, variance, radius) {
  const CVector3f axis = normal.AsNormalized();
  mXAxis = GetXAxis(axis, axis.GetX());
  mYAxis = CVector3f::Cross(axis, mXAxis);
}

bool CVECircleWithVariance::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f center = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, center);
  float start = 0.f;
  mInput2->GetValue(ctx, frame, start);
  int sections = mSections.mCounts[0];
  if (sections == 0) {
    mInput3->GetValue(ctx, frame, sections);
  }
  float variance = 0.f;
  mInput4->GetValue(ctx, frame, variance);
  float radius = 0.f;
  mInput5->GetValue(ctx, frame, radius);
  int index;
  if (mSections.mShuffler.mUsed.mHasId) {
    index = mSections.mShuffler.NextIndex(ctx);
  } else {
    index = ctx.mSystem->GetTotalParticlesCreated();
  }
  const float step = 360.f / float(sections);
  const float degrees = start + step * float(index) + GetVariance(ctx, variance * step * 0.5f);
  const float angle = WrapAngleF(degrees * skDegreesToRadians);
  out = center + mXAxis * radius * RoughCosF(angle) + mYAxis * radius * RoughSinF(angle);
  return true;
}

void CVECircleWithVariance::FinalizeRef(CBuildContext& ctx) {
  if (mSections.mShuffler.mUsed.mHasId) {
    mSections.mShuffler.mUsed = ctx.FinalizeRef(mSections.mShuffler.mUsed, 0xffff);
  }
  IElement::FinalizeRef(ctx);
}

bool CVECircleWithVariance::Compile(CBuildContext& ctx, IElement* parent) {
  switch (mSections.mDimensions) {
  case 1:
    mSections.Compile1d(ctx);
    break;
  case 2:
    mSections.Compile2d(ctx);
    break;
  }
  return true;
}

CVECircleCluster::CVECircleCluster(CElementTypeVector& center, const CVector3f& normal, int steps,
                                   CElementTypeReal& spread)
: IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VECircleCluster, center, spread)
, mAngleStep(360.f / float(steps) * skDegreesToRadians) {
  const CVector3f axis = normal.IsNormalizable() ? normal.AsNormalized() : CVector3f(0.f, 0.f, 1.f);
  mXAxis = GetXAxis(normal, axis.GetX());
  mYAxis = CVector3f::Cross(axis, mXAxis);
}

bool CVECircleCluster::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f center = CVector3f::skZeroVector;
  const float angle = mAngleStep * float(frame);
  mInput1->GetValue(ctx, frame, center);
  float spread;
  mInput2->GetValue(ctx, frame, spread);
  const CVector3f place = mXAxis * cosf(angle) + center + mYAxis * sinf(angle);
  const float size = place.Magnitude() * spread;
  CVector3f random;
  ctx.mRandom->GetVector3f(&random);
  out = random * size + place;
  return true;
}

CVELineWithVariance::CVELineWithVariance(CElementTypeVector& from, CElementTypeVector& to,
                                         CElementTypeInt& sections, CElementTypeReal& variance)
: IElement_Sub4(NEvaluator::kVT_Vector, NEvaluator::kET_VELineWithVariance, from, to, sections,
                variance) {}

bool CVELineWithVariance::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f from = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, from);
  CVector3f to = CVector3f::skZeroVector;
  mInput2->GetValue(ctx, frame, to);
  int sections = mSections.mCounts[0];
  if (sections == 0) {
    mInput3->GetValue(ctx, frame, sections);
  }
  sections = sections < 2 ? 1 : sections;
  float variance = 0.f;
  mInput4->GetValue(ctx, frame, variance);
  const CVector3f line = to - from;
  const float length = line.Magnitude();
  if (__builtin_fabsf(length) < 1e-05f) {
    out = from;
    return true;
  }
  const float step = length / float(sections);
  const float half = step * 0.5f;
  int index;
  if (mSections.mShuffler.mUsed.mHasId) {
    index = mSections.mShuffler.NextIndex(ctx);
  } else {
    index = ctx.mSystem->GetTotalParticlesCreated() % sections;
  }
  out = from + line * ((half + step * float(index) + GetVariance(ctx, variance * half)) / length);
  return true;
}

void CVELineWithVariance::FinalizeRef(CBuildContext& ctx) {
  if (mSections.mShuffler.mUsed.mHasId) {
    mSections.mShuffler.mUsed = ctx.FinalizeRef(mSections.mShuffler.mUsed, 0xffff);
  }
  IElement::FinalizeRef(ctx);
}

bool CVELineWithVariance::Compile(CBuildContext& ctx, IElement* parent) {
  switch (mSections.mDimensions) {
  case 1:
    mSections.Compile1d(ctx);
    break;
  case 2:
    mSections.Compile2d(ctx);
    break;
  }
  return true;
}

bool CVEPulse::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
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

CVEKeyframeEmitter::CVEKeyframeEmitter(CInputStream& in)
: IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEKeyframeEmitter)
, mTimeType(NParticle::EKeyframeTimeType(in.ReadInt32()))
, x1c_(in.ReadInt32())
, mLoop(in.ReadBool())
, x21_(in.ReadBool())
, mEnd(in.ReadInt32())
, mStart(in.ReadInt32())
, mKeys(in) {}

CVEKeyframeEmitter::~CVEKeyframeEmitter() {}

static inline CVector3f Lerp(const CVector3f& a, const CVector3f& b, float t) {
  return a * (1.f - t) + b * t;
}

bool CVEKeyframeEmitter::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  const NEvaluator::CVarContextTime* time;
  switch (mTimeType) {
  case NParticle::kKTT_Emitter:
    out = mKeys[ctx.mTimes[NEvaluator::kVCT_System].GetAnimTime(mLoop, mStart, mEnd)];
    return true;
  case NParticle::kKTT_Line:
    time = &ctx.mTimes[NEvaluator::kVCT_Line];
    break;
  default:
    time = &ctx.mTimes[NEvaluator::kVCT_Particle];
    break;
  }
  if (time->mPercent == 100) {
    out = mKeys[100];
  } else {
    out = Lerp(mKeys[time->mPercent], mKeys[time->mPercent + 1], time->mPercentRemainder);
  }
  return true;
}

CVEKeyframeInput::CVEKeyframeInput(CBuildContext& ctx, CInputStream& in, bool loop, int count,
                                   float loopStart, float start, float rate)
: IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEKeyframeInput, CElementTypeReal(nullptr))
, mCurve(loop, count, loopStart, start, rate)
, mKeys(in) {
  IElement* const input = CParticleDataFactory::GetRealElement(ctx, in).get();
  delete mInput1;
  mInput1 = input;
}

CVEKeyframeInput::~CVEKeyframeInput() {}

bool CVEKeyframeInput::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float v = 0.f;
  mInput1->GetValue(ctx, frame, v);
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

CVEKeyframeWholeSwoosh::CVEKeyframeWholeSwoosh(CInputStream& in)
: CElementKeyframeWholeSwoosh< CVector3f >(NEvaluator::kVT_Vector,
                                           NEvaluator::kET_VEKeyframeWholeSwoosh, in) {}

template <>
bool CElementKeyframeWholeSwoosh< CVector3f >::GetValue(const CVarContext& ctx, int frame,
                                                        CVector3f& out) const {
  const NEvaluator::CVarContextSwooshTime& time = *ctx.mSwooshTime;
  if (time.mPercent >= 100) {
    out = mKeys.back();
  } else {
    out = Lerp(mKeys[time.mPercent], mKeys[time.mPercent + 1], time.mPercentRemainder);
  }
  return true;
}

static inline const SSwooshData& GetNode(const CVarContext& ctx) {
  return *reinterpret_cast< const SSwooshData* >(ctx.mParticle);
}

bool CVEParticleSystemSpaceLocation_PART::GetValue(const CVarContext& ctx, int frame,
                                                   CVector3f& out) const {
  out = ctx.mParticle->mPos;
  return true;
}

bool CVEParticleSystemSpaceLocation_SWSH::GetValue(const CVarContext& ctx, int frame,
                                                   CVector3f& out) const {
  out = GetNode(ctx).mTranslation;
  return true;
}

bool CVEParticleEmitterSpaceLocation::GetValue(const CVarContext& ctx, int frame,
                                               CVector3f& out) const {
  CVector3f location;
  mInput1->GetValue(ctx, frame, location);
  const CParticleGen& system = *ctx.mSystem;
  const CParticleDescription* const description = *system.mDescription;
  const CCoordsExt coords(CCoords(system.GetVar< CQuaternion >(description->mEmitterRotationVar),
                                  CVector3f(1.f, 1.f, 1.f),
                                  system.GetVar< CVector3f >(description->mEmitterTranslationVar)));
  out = coords.TransformInv(location);
  return true;
}

bool CVEParticleWorldSpaceLocation::GetValue(const CVarContext& ctx, int frame,
                                             CVector3f& out) const {
  CVector3f location;
  mInput1->GetValue(ctx, frame, location);
  const CParticleGen& system = *ctx.mSystem;
  const CParticleDescription* const description = *system.mDescription;
  const CVector3f& scale = system.GetVar< CVector3f >(description->mSystemScaleVar);
  const CQuaternion& rotation = system.GetVar< CQuaternion >(description->mSystemRotationVar);
  const CVector3f& translation = system.GetVar< CVector3f >(description->mSystemTranslationVar);
  out = translation + rotation.Transform(CVector3f::ByElementMultiply(scale, location));
  return true;
}

bool CVEParticleOldLocation::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  out = ctx.mParticle->mPrevPos;
  return true;
}

bool CVEParticleVelocity_PART::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  out = ctx.mParticle->mVel;
  return true;
}

bool CVEParticleVelocity_SWSH::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  out = GetNode(ctx).mVelocity;
  return true;
}

bool CVEParticleLocationDelta::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  out = ctx.mParticle->mPos - ctx.mParticle->mPrevPos;
  return true;
}

static inline const CQuaternion& GetChildRotation(const CVarContext& ctx) {
  return ctx.mSystem->GetVar< CQuaternion >(ctx.mSystem->mDescription->mChildRotation);
}

bool CVEInternalOrientationForward::GetValue(const CVarContext& ctx, int frame,
                                             CVector3f& out) const {
  out = GetChildRotation(ctx).GetForwardVector();
  return true;
}

bool CVEInternalOrientationUp::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  out = GetChildRotation(ctx).GetUpVector();
  return true;
}

bool CVEInternalOrientationRight::GetValue(const CVarContext& ctx, int frame,
                                           CVector3f& out) const {
  out = -GetChildRotation(ctx).GetLeftVector();
  return true;
}

CVEColorToVector::CVEColorToVector(CElementTypeColor& a)
: IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEColorToVector, a) {}

bool CVEColorToVector::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CColor4f16 color = CColor4f16::Black();
  mInput1->GetValue(ctx, frame, color);
  out = CVector3f(color.GetRed(), color.GetGreen(), color.GetBlue());
  return true;
}

bool CVEColorToVector::GetConstValue(CVector3f& out) const {
  CColor4f16 color = CColor4f16::Black();
  if (!mInput1->GetConstValue(color)) {
    return false;
  }
  out = CVector3f(color.GetRed(), color.GetGreen(), color.GetBlue());
  return true;
}

bool CVEAdditionalValue::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  return NElement::GetVar(ctx, mAddress, out);
}

bool CVEParentAdditionalValue::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  return NElement::GetParentVar(ctx, mAddress, mFallback, out);
}

bool CVETopmostAdditionalValue::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  return NElement::GetTopmostVar(ctx, mAddress, mFallback, out);
}

bool CVEOrderAfter::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  return mInput1->GetValue(ctx, frame, out);
}

bool CVEConditional::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  bool condition = false;
  mInput1->GetValue(ctx, frame, condition);
  return (condition ? mInput3 : mInput2)->GetValue(ctx, frame, out);
}

bool CVEConditional::GetConstValue(CVector3f& out) const {
  bool condition = false;
  if (!mInput1->GetConstValue(condition)) {
    return false;
  }
  return (condition ? mInput3 : mInput2)->GetConstValue(out);
}

bool CVECameraPositionInWorldSpace::GetValue(const CVarContext& ctx, int frame,
                                             CVector3f& out) const {
  out = CParticleGen::GetCameraTransform(ctx).GetTranslation();
  return true;
}

CVECameraPositionInSystemSpace::CVECameraPositionInSystemSpace()
: IElement_Sub3(NEvaluator::kVT_Vector, NEvaluator::kET_VECameraPositionInSystemSpace,
                CElementTypeVector(nullptr), CElementTypeRotation(nullptr),
                CElementTypeVector(nullptr)) {}

bool CVECameraPositionInSystemSpace::Compile(CBuildContext& ctx, IElement* parent) {
  const NEvaluator::SAddVarAddress scale = ctx.mAddresses[2];
  const NEvaluator::SAddVarAddress rotation = ctx.mAddresses[3];
  const NEvaluator::SAddVarAddress translation = ctx.mAddresses[4];
  mInput1 = ctx.AddRefVar(scale);
  mInput2 = ctx.AddRefVar(rotation);
  mInput3 = ctx.AddRefVar(translation);
  return IElement::Compile(ctx, parent);
}

bool CVECameraPositionInSystemSpace::GetValue(const CVarContext& ctx, int frame,
                                              CVector3f& out) const {
  const CTransform4f& camera = CParticleGen::GetCameraTransform(ctx);
  CCoordsExt coords;
  mInput1->GetValue(ctx, 0, coords.mScale);
  mInput2->GetValue(ctx, 0, coords.mRotation);
  mInput3->GetValue(ctx, 0, coords.mTranslation);
  coords.UpdateInverseScale();
  out = coords.TransformInv(camera.GetTranslation());
  return true;
}

bool CVEBonePosition::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  const IParticleChar* character = ctx.GetAnimContext();
  if (character == nullptr) {
    return false;
  }
  int bone;
  if (!mInput1->GetValue(ctx, frame, bone)) {
    return false;
  }
  return character->GetBoneLocation(&out, bone);
}

// Never finished.
bool CVEBoneScale::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  if (ctx.GetAnimContext() != nullptr) {
    int bone;
    mInput1->GetValue(ctx, frame, bone);
  }
  return false;
}

bool CVEExternalValue::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  if (const CParticleExternalData* external = ctx.mSystem->mExternalData.get()) {
    out = *reinterpret_cast< const CVector3f* >(&external->mVars[mIndex]);
    return true;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool CVEProxyValue::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  ctx.GetActorInfoProxy();
  return mInput1->GetValue(ctx, frame, out);
}

bool CVENormalizedCompensatedVelocity::GetValue(const CVarContext& ctx, int frame,
                                                CVector3f& out) const {
  const CVector3f& velocity = ctx.mParticle->mVel;
  const float squared = velocity.MagSquared();
  if (squared > 1.4210855e-14f) {
    out = velocity * FastInvSqrtF(squared);
  } else {
    out = CVector3f(0.f, 1.f, 0.f);
  }
  return true;
}

bool CVEVelocityCalc::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  if (ctx.mVars[mNow.mContext] == nullptr || ctx.mVars[mLast.mContext] == nullptr) {
    return false;
  }
  const CVector3f& now = ctx.Var< CVector3f >(mNow);
  CVector3f& last = ctx.Var< CVector3f >(mLast);
  out = frame == 0 ? CVector3f(0.f, 0.f, 0.f) : now - last;
  last = now;
  return true;
}

void CVEVelocityCalc::FinalizeRef(CBuildContext& ctx) {
  mNow = ctx.FinalizeRef(mNow, 0xffff);
  mLast = ctx.FinalizeRef(mLast, 0xffff);
}

static inline void AddRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                          const NEvaluator::SAddVarAddress& address) {
  if (refs.size() + 1 > refs.capacity()) {
    refs.reserve(refs.capacity() + 4);
  }
  refs.push_back(address);
}

int CVEVelocityCalc::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                               NEvaluator::EVarContext context, CBuildContext& ctx) const {
  if (mNow.mContext == context) {
    AddRef(refs, mNow);
  }
  if (mLast.mContext == context) {
    AddRef(refs, mLast);
  }
  return 0;
}

bool CVESwooshDirection::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  const CParticleSwoosh& swoosh = *static_cast< const CParticleSwoosh* >(ctx.mSystem);
  const int index = swoosh.GetNodeIndex(GetNode(ctx));
  const rstl::optional_object< int > prev = swoosh.GetPrevSwooshPointIndex(index);
  const CVector3f* from = prev.valid() ? &swoosh.GetNode(*prev).mTranslation : nullptr;
  const CVector3f* to = &swoosh.GetNode(index).mTranslation;
  const rstl::optional_object< int > next = swoosh.GetNextSwooshPointIndex(index);
  if (next.valid()) {
    if (from == nullptr) {
      from = to;
    }
    to = &swoosh.GetNode(*next).mTranslation;
  } else if (from == nullptr) {
    return false;
  }
  const CVector3f direction = *to - *from;
  out = direction.IsNormalizable() ? direction.AsNormalized() : CVector3f(0.f, 0.f, 1.f);
  return true;
}

bool CVESwooshSplineNodeOffset::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  float x;
  float y;
  if (!mInput1->GetValue(ctx, frame, x) || !mInput2->GetValue(ctx, frame, y)) {
    return false;
  }
  out = CVector3f(x, y, 0.f);
  return true;
}

bool CVESwooshSplineNodeOffset::GetConstValue(CVector3f& out) const {
  float x;
  float y;
  if (!mInput1->GetConstValue(x) || !mInput2->GetConstValue(y)) {
    return false;
  }
  out = CVector3f(x, y, 0.f);
  return true;
}

bool MPT_CVEConvertToXLeftYUpZForward::GetValue(const CVarContext& ctx, int frame,
                                                CVector3f& out) const {
  CVector3f v;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = CVector3f(-v.GetX(), v.GetZ(), v.GetY());
  return true;
}

bool MPT_CVEConvertToXLeftYUpZForward::GetConstValue(CVector3f& out) const {
  CVector3f v;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = CVector3f(-v.GetX(), v.GetZ(), v.GetY());
  return true;
}

bool MPT_CVEConvertToXLeftYUpZForward::ResolveInitialOnlyConflict() {
  return mInput1->GetIsInitialOnly();
}

bool MPT_CVEConvertScaleToXLeftYUpZForward::GetValue(const CVarContext& ctx, int frame,
                                                     CVector3f& out) const {
  CVector3f v;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = CVector3f(v.GetX(), v.GetZ(), v.GetY());
  return true;
}

bool MPT_CVEConvertScaleToXLeftYUpZForward::GetConstValue(CVector3f& out) const {
  CVector3f v;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = CVector3f(v.GetX(), v.GetZ(), v.GetY());
  return true;
}

bool MPT_CVEConvertScaleToXLeftYUpZForward::ResolveInitialOnlyConflict() {
  return mInput1->GetIsInitialOnly();
}

static inline const CVectorFieldElement* GetField(const IElement* element) {
  return static_cast< const CVectorFieldElement* >(element);
}

bool CVECurlNoise_Perlin3d::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput3->GetValue(ctx, frame, strength);
  CVector3f noise;
  if (mInput4 != nullptr) {
    GetField(mInput4)->Evaluate(place, noise);
  } else {
    mInput2->GetValue(ctx, frame, scale);
    noise = CMath::CurlNoise3d(place.GetX() * scale, place.GetY() * scale, place.GetZ() * scale,
                               skNoiseStep, skNoiseSize);
  }
  out = CVector3f::ByElementMultiply(noise, strength);
  return true;
}

bool CVECurlNoise_Perlin3d::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput3->GetConstValue(strength)) {
    return false;
  }
  CVector3f noise;
  if (mInput4 != nullptr) {
    GetField(mInput4)->Evaluate(place, noise);
  } else {
    if (!mInput2->GetConstValue(scale)) {
      return false;
    }
    noise = CMath::CurlNoise3d(place.GetX() * scale, place.GetY() * scale, place.GetZ() * scale,
                               skNoiseStep, skNoiseSize);
  }
  out = CVector3f::ByElementMultiply(noise, strength);
  return true;
}

bool CVECurlNoise_PerlinOctave3d::GetValue(const CVarContext& ctx, int frame,
                                           CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput2->GetValue(ctx, frame, scale);
  mInput3->GetValue(ctx, frame, octaves);
  mInput4->GetValue(ctx, frame, persistence);
  mInput5->GetValue(ctx, frame, strength);
  const CVector3f noise = CParticleMath::CurlNoise_PerlinOctave3d(
      place.GetX(), place.GetY(), place.GetZ(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f::ByElementMultiply(noise, strength);
  return true;
}

bool CVECurlNoise_PerlinOctave3d::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(octaves) || !mInput4->GetConstValue(persistence) ||
      !mInput5->GetConstValue(strength)) {
    return false;
  }
  const CVector3f noise = CParticleMath::CurlNoise_PerlinOctave3d(
      place.GetX(), place.GetY(), place.GetZ(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f::ByElementMultiply(noise, strength);
  return true;
}

bool CVECurlNoise_Perlin2dSliceXY::GetValue(const CVarContext& ctx, int frame,
                                            CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput2->GetValue(ctx, frame, scale);
  mInput3->GetValue(ctx, frame, strength);
  const CVector2f noise = CMath::CurlNoise2dSliceXY(place.GetX() * scale, place.GetY() * scale,
                                                    skNoiseStep, skNoiseSize);
  out = CVector3f(noise.GetX() * strength.GetX(), noise.GetY() * strength.GetY(), 0.f);
  return true;
}

bool CVECurlNoise_Perlin2dSliceXY::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(strength)) {
    return false;
  }
  const CVector2f noise = CMath::CurlNoise2dSliceXY(place.GetX() * scale, place.GetY() * scale,
                                                    skNoiseStep, skNoiseSize);
  out = CVector3f(noise.GetX() * strength.GetX(), noise.GetY() * strength.GetY(), 0.f);
  return true;
}

bool CVECurlNoise_PerlinOctave2dSliceXY::GetValue(const CVarContext& ctx, int frame,
                                                  CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput2->GetValue(ctx, frame, scale);
  mInput3->GetValue(ctx, frame, octaves);
  mInput4->GetValue(ctx, frame, persistence);
  mInput5->GetValue(ctx, frame, strength);
  const CVector2f noise = CParticleMath::CurlNoise_PerlinOctave2dSliceXY(
      place.GetX(), place.GetY(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f(noise.GetX() * strength.GetX(), noise.GetY() * strength.GetY(), 0.f);
  return true;
}

bool CVECurlNoise_PerlinOctave2dSliceXY::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(octaves) || !mInput4->GetConstValue(persistence) ||
      !mInput5->GetConstValue(strength)) {
    return false;
  }
  const CVector2f noise = CParticleMath::CurlNoise_PerlinOctave2dSliceXY(
      place.GetX(), place.GetY(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f(noise.GetX() * strength.GetX(), noise.GetY() * strength.GetY(), 0.f);
  return true;
}

bool CVECurlNoise_Perlin2dSliceXZ::GetValue(const CVarContext& ctx, int frame,
                                            CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput2->GetValue(ctx, frame, scale);
  mInput3->GetValue(ctx, frame, strength);
  const CVector2f noise = CMath::CurlNoise2dSliceXZ(place.GetX() * scale, place.GetZ() * scale,
                                                    skNoiseStep, skNoiseSize);
  out = CVector3f(noise.GetX() * strength.GetX(), 0.f, noise.GetY() * strength.GetZ());
  return true;
}

bool CVECurlNoise_Perlin2dSliceXZ::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(strength)) {
    return false;
  }
  const CVector2f noise = CMath::CurlNoise2dSliceXZ(place.GetX() * scale, place.GetZ() * scale,
                                                    skNoiseStep, skNoiseSize);
  out = CVector3f(noise.GetX() * strength.GetX(), 0.f, noise.GetY() * strength.GetZ());
  return true;
}

bool CVECurlNoise_PerlinOctave2dSliceXZ::GetValue(const CVarContext& ctx, int frame,
                                                  CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput2->GetValue(ctx, frame, scale);
  mInput3->GetValue(ctx, frame, octaves);
  mInput4->GetValue(ctx, frame, persistence);
  mInput5->GetValue(ctx, frame, strength);
  const CVector2f noise = CParticleMath::CurlNoise_PerlinOctave2dSliceXZ(
      place.GetX(), place.GetZ(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f(noise.GetX() * strength.GetX(), 0.f, noise.GetY() * strength.GetZ());
  return true;
}

bool CVECurlNoise_PerlinOctave2dSliceXZ::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(octaves) || !mInput4->GetConstValue(persistence) ||
      !mInput5->GetConstValue(strength)) {
    return false;
  }
  const CVector2f noise = CParticleMath::CurlNoise_PerlinOctave2dSliceXZ(
      place.GetX(), place.GetZ(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f(noise.GetX() * strength.GetX(), 0.f, noise.GetY() * strength.GetZ());
  return true;
}

bool CVECurlNoise_Perlin2dSliceYZ::GetValue(const CVarContext& ctx, int frame,
                                            CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput2->GetValue(ctx, frame, scale);
  mInput3->GetValue(ctx, frame, strength);
  const CVector2f noise = CMath::CurlNoise2dSliceYZ(place.GetY() * scale, place.GetZ() * scale,
                                                    skNoiseStep, skNoiseSize);
  out = CVector3f(0.f, noise.GetX() * strength.GetY(), noise.GetY() * strength.GetZ());
  return true;
}

bool CVECurlNoise_Perlin2dSliceYZ::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(strength)) {
    return false;
  }
  const CVector2f noise = CMath::CurlNoise2dSliceYZ(place.GetY() * scale, place.GetZ() * scale,
                                                    skNoiseStep, skNoiseSize);
  out = CVector3f(0.f, noise.GetX() * strength.GetY(), noise.GetY() * strength.GetZ());
  return true;
}

bool CVECurlNoise_PerlinOctave2dSliceYZ::GetValue(const CVarContext& ctx, int frame,
                                                  CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  mInput1->GetValue(ctx, frame, place);
  mInput2->GetValue(ctx, frame, scale);
  mInput3->GetValue(ctx, frame, octaves);
  mInput4->GetValue(ctx, frame, persistence);
  mInput5->GetValue(ctx, frame, strength);
  const CVector2f noise = CParticleMath::CurlNoise_PerlinOctave2dSliceYZ(
      place.GetY(), place.GetZ(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f(0.f, noise.GetX() * strength.GetY(), noise.GetY() * strength.GetZ());
  return true;
}

bool CVECurlNoise_PerlinOctave2dSliceYZ::GetConstValue(CVector3f& out) const {
  CVector3f place;
  float scale = 1.f;
  int octaves = 1;
  float persistence = 1.f;
  CVector3f strength;
  if (!mInput1->GetConstValue(place) || !mInput2->GetConstValue(scale) ||
      !mInput3->GetConstValue(octaves) || !mInput4->GetConstValue(persistence) ||
      !mInput5->GetConstValue(strength)) {
    return false;
  }
  const CVector2f noise = CParticleMath::CurlNoise_PerlinOctave2dSliceYZ(
      place.GetY(), place.GetZ(), scale, octaves, persistence, skNoiseStep);
  out = CVector3f(0.f, noise.GetX() * strength.GetY(), noise.GetY() * strength.GetZ());
  return true;
}

bool CVEDominantLightDirectionInWorldSpace::GetValue(const CVarContext& ctx, int frame,
                                                     CVector3f& out) const {
  int id = 1;
  if (const CActorInfoProxy* proxy = ctx.GetActorInfoProxy()) {
    id = proxy->GetStateManagerId(ctx);
  }
  out = CParticleGen::GetDominantLightDirectionById(id);
  return true;
}

CVESelection::CVESelection(CElementTypeInt& index, int count)
: CElementArray< CVector3f >(NEvaluator::kVT_Vector, NEvaluator::kET_VESelection, index, count) {}
