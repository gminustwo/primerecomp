#include "Kyoto/Particles/CEmitterElement.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Math/SinCos.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/NElementUtils.hpp"
#include "rstl/new.hpp"

using NEvaluator::CVarContext;

static const float skDegreesToRadians = 0.017453292f;

// Up to so much more or less.
static inline float GetVariance(const CVarContext& ctx, float variance) {
  return (variance + variance) * NElement::RandomFloat(ctx) - variance;
}

static inline float RandomRange(const CVarContext& ctx, float min, float max) {
  return NElement::RandomFloat(ctx) * (max - min) + min;
}

// Another section for each particle: shuffled, or one after another.
static inline int GetSection(const CSectionedElementData& data, const CVarContext& ctx,
                             int sections) {
  if (data.mShuffler.mUsed.mHasId) {
    return data.mShuffler.NextIndex(ctx);
  }
  return ctx.mSystem->GetTotalParticlesCreated() % sections;
}

// Around Y, by the angle's cosine.
static inline CVector3f GetDirection(float cosAngle, float around) {
  const float s = CMath::SqrtF(1.f - cosAngle * cosAngle);
  return CVector3f(RoughSinF(around) * s, cosAngle, s * RoughCosF(around));
}

CEESelection::CEESelection(CElementTypeInt& index, int count)
: CElementArray2T< CVector3f, CVector3f >(NEvaluator::kVT_Emitter, NEvaluator::kET_EESelection,
                                          index, count) {}

CEESimpleEmitter::CEESimpleEmitter(CElementTypeVector& position, CElementTypeVector& velocity)
: IElement_Sub2(NEvaluator::kVT_Emitter, NEvaluator::kET_EESimpleEmitter, position, velocity) {}

CEESimpleEmitter* CEESimpleEmitter::LoadFromStream(CBuildContext& ctx, CInputStream& in) {
  CElementTypeVector position = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeVector velocity = CParticleDataFactory::GetVectorElement(ctx, in);
  return new ("NA", nullptr) CEESimpleEmitter(position, velocity);
}

bool CEESimpleEmitter::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                                CVector3f& velocity) const {
  mInput1->GetValue(ctx, frame, position);
  if (mInput2 != nullptr) {
    mInput2->GetValue(ctx, frame, velocity);
  } else {
    velocity = CVector3f::skZeroVector;
  }
  return true;
}

bool CEESimpleEmitter::Compile(CBuildContext& ctx, IElement* parent) {
  mInput1->Compile(ctx, this);
  mInput2->Compile(ctx, this);
  return true;
}

CVESphere::CVESphere(CElementTypeVector& center, CElementTypeReal& radius, CElementTypeReal& speed)
: IElement_Sub3(NEvaluator::kVT_Emitter, NEvaluator::kET_VESphere, center, radius, speed) {}

bool CVESphere::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                         CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  float radius;
  float speed;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, radius);
  mInput3->GetValue(ctx, frame, speed);
  CVector3f direction;
  do {
    ctx.mRandom->GetVector3f(&direction);
    direction =
        CVector3f(direction.GetX() - 0.5f, direction.GetY() - 0.5f, direction.GetZ() - 0.5f);
    direction.Normalize();
  } while (direction.MagSquared() < 1e-24f);
  position = center + direction * radius;
  velocity = direction * speed;
  return true;
}

CVESphereWithVariance::CVESphereWithVariance(CElementTypeVector& center, CElementTypeReal& radius,
                                             CElementTypeReal& speed, CElementTypeInt& sections,
                                             CElementTypeReal& variance,
                                             CElementTypeInt& aroundSections,
                                             CElementTypeReal& aroundVariance)
: IElement_Sub7(NEvaluator::kVT_Emitter, NEvaluator::kET_VESphereWithVariance, center, radius,
                speed, sections, variance, aroundSections, aroundVariance) {}

bool CVESphereWithVariance::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                                     CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  float radius = 0.f;
  float speed = 0.f;
  int sections = mSections.mCounts[0];
  float variance = 0.f;
  int aroundSections = mSections.mCounts[1];
  float aroundVariance = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, radius);
  mInput3->GetValue(ctx, frame, speed);
  if (sections == 0) {
    mInput4->GetValue(ctx, frame, sections);
  }
  mInput5->GetValue(ctx, frame, variance);
  if (aroundSections == 0) {
    mInput6->GetValue(ctx, frame, aroundSections);
  }
  mInput7->GetValue(ctx, frame, aroundVariance);
  sections = sections < 2 ? 1 : sections;
  aroundSections = aroundSections < 2 ? 1 : aroundSections;
  const int index = GetSection(mSections, ctx, sections * aroundSections);
  const int section = index / aroundSections;
  const int around = index % aroundSections;
  const float cosMin = CMath::FastCosR(CMath::skPi);
  const float cosStep = (1.f - cosMin) / float(sections);
  const float cosHalf = cosStep * 0.5f;
  const float cosAngle =
      cosHalf + (cosMin + cosStep * float(section)) + GetVariance(ctx, variance * cosHalf);
  const float aroundStep = 360.f / float(aroundSections);
  const float aroundHalf = aroundStep * 0.5f;
  const float aroundAngle = aroundStep * float(around) + aroundHalf +
                            GetVariance(ctx, aroundVariance * aroundHalf) - 180.f;
  const CVector3f direction = GetDirection(cosAngle, WrapAngleF(aroundAngle * skDegreesToRadians));
  position = center + direction * radius;
  velocity = direction * speed;
  return true;
}

void CVESphereWithVariance::FinalizeRef(CBuildContext& ctx) {
  if (mSections.mShuffler.mUsed.mHasId) {
    mSections.mShuffler.mUsed = ctx.FinalizeRef(mSections.mShuffler.mUsed, 0xffff);
  }
  IElement::FinalizeRef(ctx);
}

bool CVESphereWithVariance::Compile(CBuildContext& ctx, IElement* parent) {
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

CVEEllipsoid::CVEEllipsoid(CElementTypeVector& center, CElementTypeVector& radii,
                           CElementTypeVector& rotation, CElementTypeReal& speed, bool onSurface)
: IElement_Sub4(NEvaluator::kVT_Emitter, NEvaluator::kET_VEEllipsoid, center, radii, rotation,
                speed)
, mOnSurface(onSurface) {}

bool CVEEllipsoid::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                            CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  CVector3f radii = CVector3f::skZeroVector;
  CVector3f rotation = CVector3f::skZeroVector;
  float speed;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, radii);
  mInput3->GetValue(ctx, frame, rotation);
  mInput4->GetValue(ctx, frame, speed);
  const float x = RandomRange(ctx, -100.f, 100.f);
  const float y = RandomRange(ctx, -100.f, 100.f);
  const float z = RandomRange(ctx, -100.f, 100.f);
  CVector3f direction = CVector3f(x, y, z) * 0.01f;
  if (direction.IsNormalizable()) {
    direction.Normalize();
  }
  if (!mOnSurface) {
    radii[0] = RandomRange(ctx, 0.f, radii[0]);
    radii[1] = RandomRange(ctx, 0.f, radii[1]);
    radii[2] = RandomRange(ctx, 0.f, radii[2]);
  }
  direction = CVector3f::ByElementMultiply(direction, radii);
  const CTransform4f xf = CParticleMath::CreateTransformFromEulerAnglesDeg_ZYX(rotation);
  direction = xf * direction;
  position = direction + center;
  if (direction.IsNormalizable()) {
    direction = direction.AsNormalized();
  }
  velocity = direction * speed;
  return true;
}

CVEEllipsoidWithVariance::CVEEllipsoidWithVariance(
    CElementTypeVector& center, CElementTypeVector& radii, CElementTypeVector& rotation,
    CElementTypeReal& speed, bool onSurface, CElementTypeInt& sections, CElementTypeReal& variance,
    CElementTypeInt& aroundSections, CElementTypeReal& aroundVariance)
: IElement_Sub8(NEvaluator::kVT_Emitter, NEvaluator::kET_VEEllipsoidWithVariance, center, radii,
                rotation, speed, sections, variance, aroundSections, aroundVariance)
, mOnSurface(onSurface) {}

bool CVEEllipsoidWithVariance::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                                        CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  CVector3f radii = CVector3f::skZeroVector;
  CVector3f rotation = CVector3f::skZeroVector;
  float speed = 0.f;
  int sections = mSections.mCounts[0];
  float variance = 0.f;
  int aroundSections = mSections.mCounts[1];
  float aroundVariance = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, radii);
  mInput3->GetValue(ctx, frame, rotation);
  mInput4->GetValue(ctx, frame, speed);
  if (sections == 0) {
    mInput5->GetValue(ctx, frame, sections);
  }
  mInput6->GetValue(ctx, frame, variance);
  if (aroundSections == 0) {
    mInput7->GetValue(ctx, frame, aroundSections);
  }
  mInput8->GetValue(ctx, frame, aroundVariance);
  sections = sections < 2 ? 1 : sections;
  aroundSections = aroundSections < 2 ? 1 : aroundSections;
  const int index = GetSection(mSections, ctx, sections * aroundSections);
  const int section = index / aroundSections;
  const int around = index % aroundSections;
  const float cosMin = CMath::FastCosR(CMath::skPi);
  const float cosStep = (1.f - cosMin) / float(sections);
  const float cosHalf = cosStep * 0.5f;
  const float cosAngle =
      cosHalf + (cosMin + cosStep * float(section)) + GetVariance(ctx, variance * cosHalf);
  const float aroundStep = 360.f / float(aroundSections);
  const float aroundHalf = aroundStep * 0.5f;
  const float aroundAngle = aroundStep * float(around) + aroundHalf +
                            GetVariance(ctx, aroundVariance * aroundHalf) - 180.f;
  CVector3f direction = CVector3f::ByElementMultiply(
      GetDirection(cosAngle, WrapAngleF(aroundAngle * skDegreesToRadians)), radii);
  if (!mOnSurface) {
    direction *= RandomRange(ctx, 0.f, 1.f);
  }
  const CTransform4f xf = CParticleMath::CreateTransformFromEulerAnglesDeg_ZYX(rotation);
  direction = xf * direction;
  position = direction + center;
  if (direction.IsNormalizable()) {
    direction = direction.AsNormalized();
  }
  velocity = direction * speed;
  return true;
}

void CVEEllipsoidWithVariance::FinalizeRef(CBuildContext& ctx) {
  if (mSections.mShuffler.mUsed.mHasId) {
    mSections.mShuffler.mUsed = ctx.FinalizeRef(mSections.mShuffler.mUsed, 0xffff);
  }
  IElement::FinalizeRef(ctx);
}

bool CVEEllipsoidWithVariance::Compile(CBuildContext& ctx, IElement* parent) {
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

CVEAngleSphere::CVEAngleSphere(CElementTypeVector& center, CElementTypeReal& radius,
                               CElementTypeReal& speed, CElementTypeRotation& rotation,
                               CElementTypeReal& xAngle, CElementTypeReal& yAngle)
: IElement_Sub6(NEvaluator::kVT_Emitter, NEvaluator::kET_VEAngleSphere, center, radius, speed,
                rotation, xAngle, yAngle) {}

bool CVEAngleSphere::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                              CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  float radius = 0.f;
  float speed = 0.f;
  CQuaternion rotation = CQuaternion::sNoRotation;
  float xAngle = 0.f;
  float yAngle = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, radius);
  mInput3->GetValue(ctx, frame, speed);
  mInput4->GetValue(ctx, frame, rotation);
  mInput5->GetValue(ctx, frame, xAngle);
  mInput6->GetValue(ctx, frame, yAngle);
  CVector2f random(0.f, 0.f);
  ctx.mRandom->GetVector2f(&random);
  const float pitch =
      WrapAngleF((xAngle * 0.5f - xAngle * random.GetX() + 0.f) * skDegreesToRadians);
  const float yaw = WrapAngleF((yAngle * 0.5f - yAngle * random.GetY() + 0.f) * skDegreesToRadians);
  const float cosPitch = RoughCosF(pitch);
  CVector3f direction = rotation.Transform(
      CVector3f(RoughSinF(yaw) * cosPitch, -RoughSinF(pitch), RoughCosF(yaw) * cosPitch));
  direction.Normalize();
  position = radius * direction + center;
  velocity = direction * speed;
  return true;
}

CVEAngleSphereWithVariance::CVEAngleSphereWithVariance(
    CElementTypeVector& center, CElementTypeRotation& rotation, CElementTypeReal& minAngle,
    CElementTypeReal& maxAngle, CElementTypeInt& sections, CElementTypeReal& variance,
    CElementTypeReal& aroundAngle, CElementTypeInt& aroundSections,
    CElementTypeReal& aroundVariance, CElementTypeReal& radius, CElementTypeReal& speed)
: IElement_Sub11(NEvaluator::kVT_Emitter, NEvaluator::kET_VEAngleSphereWithVariance, center,
                 rotation, minAngle, maxAngle, sections, variance, aroundAngle, aroundSections,
                 aroundVariance, radius, speed) {}

bool CVEAngleSphereWithVariance::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                                          CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  CQuaternion rotation = CQuaternion::sNoRotation;
  float minAngle;
  float maxAngle = 0.f;
  int sections = mSections.mCounts[0];
  float variance = 0.f;
  float aroundAngle = 0.f;
  int aroundSections = mSections.mCounts[1];
  float aroundVariance = 0.f;
  float radius = 0.f;
  float speed = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, rotation);
  mInput3->GetValue(ctx, frame, minAngle);
  mInput4->GetValue(ctx, frame, maxAngle);
  if (sections == 0) {
    mInput5->GetValue(ctx, frame, sections);
  }
  mInput6->GetValue(ctx, frame, variance);
  mInput7->GetValue(ctx, frame, aroundAngle);
  if (aroundSections == 0) {
    mInput8->GetValue(ctx, frame, aroundSections);
  }
  mInput9->GetValue(ctx, frame, aroundVariance);
  mInput10->GetValue(ctx, frame, radius);
  mInput11->GetValue(ctx, frame, speed);
  sections = sections < 2 ? 1 : sections;
  aroundSections = aroundSections < 2 ? 1 : aroundSections;
  const int index = GetSection(mSections, ctx, sections * aroundSections);
  const int section = index / aroundSections;
  const int around = index % aroundSections;
  const float cosMin = CMath::FastCosR(minAngle * skDegreesToRadians);
  const float cosMax = CMath::FastCosR(maxAngle * skDegreesToRadians);
  const float cosStep = (cosMin - cosMax) / float(sections);
  const float cosHalf = cosStep * 0.5f;
  const float cosAngle =
      cosHalf + (cosMax + cosStep * float(section)) + GetVariance(ctx, variance * cosHalf);
  const float aroundStep = aroundAngle / float(aroundSections);
  const float aroundHalf = aroundStep * 0.5f;
  const float degrees = aroundStep * float(around) + aroundHalf +
                        GetVariance(ctx, aroundVariance * aroundHalf) - aroundAngle * 0.5f;
  const CVector3f direction =
      rotation.Transform(GetDirection(cosAngle, WrapAngleF(degrees * skDegreesToRadians)));
  position = center + direction * radius;
  velocity = direction * speed;
  return true;
}

void CVEAngleSphereWithVariance::FinalizeRef(CBuildContext& ctx) {
  if (mSections.mShuffler.mUsed.mHasId) {
    mSections.mShuffler.mUsed = ctx.FinalizeRef(mSections.mShuffler.mUsed, 0xffff);
  }
  IElement::FinalizeRef(ctx);
}

bool CVEAngleSphereWithVariance::Compile(CBuildContext& ctx, IElement* parent) {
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

CVEAngleSphere_Deprecated::CVEAngleSphere_Deprecated(
    CElementTypeVector& center, CElementTypeReal& radius, CElementTypeReal& speed,
    CElementTypeReal& xBias, CElementTypeReal& yBias, CElementTypeReal& xAngle,
    CElementTypeReal& yAngle)
: IElement_Sub7(NEvaluator::kVT_Emitter, NEvaluator::kET_VEAngleSphere, center, radius, speed,
                xBias, yBias, xAngle, yAngle) {}

bool CVEAngleSphere_Deprecated::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                                         CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  float radius = 0.f;
  float speed = 0.f;
  float xBias = 0.f;
  float yBias = 0.f;
  float xAngle = 0.f;
  float yAngle = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, radius);
  mInput3->GetValue(ctx, frame, speed);
  mInput4->GetValue(ctx, frame, xBias);
  mInput5->GetValue(ctx, frame, yBias);
  mInput6->GetValue(ctx, frame, xAngle);
  mInput7->GetValue(ctx, frame, yAngle);
  CVector2f random(0.f, 0.f);
  ctx.mRandom->GetVector2f(&random);
  const float pitch =
      WrapAngleF((xBias + (xAngle * 0.5f - xAngle * random.GetX())) * skDegreesToRadians);
  const float yaw =
      WrapAngleF((yBias + (yAngle * 0.5f - yAngle * random.GetY())) * skDegreesToRadians);
  const float cosPitch = RoughCosF(pitch);
  CVector3f direction(RoughSinF(yaw) * cosPitch, RoughCosF(yaw) * cosPitch, RoughSinF(pitch));
  direction.Normalize();
  position = radius * direction + center;
  velocity = direction * speed;
  return true;
}

CVEPlane::CVEPlane(CElementTypeVector& center, const CVector3f& rotation, float spreadAngle,
                   CElementTypeVector& velocity, CElementTypeReal& xRange, CElementTypeReal& zRange)
: IElement_Sub4(NEvaluator::kVT_Emitter, NEvaluator::kET_VEPlane, center, velocity, xRange, zRange)
, mRotation(CParticleMath::CreateTransformFromEulerAnglesDeg_ZYX(rotation).BuildMatrix3f())
, mSpreadAngle(spreadAngle)
, mSpreadCos(0.f)
, mSpreadSin(0.f)
, mHasSpread(false) {
  if (mSpreadAngle != 0.f) {
    mSpreadAngle *= skDegreesToRadians;
    mSpreadCos = CMath::FastCosR(mSpreadAngle);
    mSpreadSin = CMath::FastSinR(mSpreadAngle);
    mHasSpread = true;
  }
}

bool CVEPlane::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                        CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  CVector3f speed = CVector3f::skZeroVector;
  float xRange = 0.f;
  float zRange = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, speed);
  mInput3->GetValue(ctx, frame, xRange);
  mInput4->GetValue(ctx, frame, zRange);
  const float x = GetVariance(ctx, xRange);
  const float z = GetVariance(ctx, zRange);
  const CVector3f place(x, 0.f, z);
  if (mHasSpread) {
    ModifyWithSpreadAngle(place, xRange, zRange, mSpreadCos, mSpreadSin, speed, speed);
  }
  position = center + mRotation * place;
  velocity = mRotation * speed;
  return true;
}

static inline float Sign(float v) { return CMath::FastFSel(v, 1.f, -1.f); }

void CVEPlane::ModifyWithSpreadAngle(const CVector3f& position, float xRange, float zRange,
                                     float spreadCos, float spreadSin, const CVector3f& velocity,
                                     CVector3f& out) {
  // The side it is nearest to.
  const float x = __builtin_fabsf(position.GetX());
  const float z = __builtin_fabsf(position.GetZ());
  const bool nearZ = zRange != 0.f && (xRange == 0.f || zRange - z < xRange - x);
  const float distance = nearZ ? z : x;
  const float range = nearZ ? zRange : xRange;
  if (spreadSin == 0.f || range == 0.f) {
    return;
  }
  const float length =
      FastSqrtF(position.GetX() * position.GetX() + position.GetZ() * position.GetZ());
  if (length == 0.f) {
    return;
  }
  CVector3f spread(position.GetX(), length / spreadSin * spreadCos, position.GetZ());
  spread.Normalize();
  spread *= velocity.Magnitude();
  if (Sign(velocity.GetY()) != Sign(spread.GetY())) {
    spread.SetY(-spread.GetY());
  }
  // All of it at the edge.
  float t;
  if (xRange == zRange) {
    t = distance / range;
  } else {
    const float longer = __builtin_fabsf(xRange - zRange);
    if ((xRange > zRange) != nearZ) {
      t = (distance - longer) / (range - longer);
    } else {
      t = distance / range;
    }
  }
  out = spread * t + velocity * (1.f - t);
}

CVEPlaneWithVariance::CVEPlaneWithVariance(CElementTypeVector& center, const CVector3f& rotation,
                                           CElementTypeReal& speed, CElementTypeReal& xRange,
                                           CElementTypeReal& zRange, float spreadAngle,
                                           CElementTypeInt& xSections, CElementTypeReal& xVariance,
                                           CElementTypeInt& zSections, CElementTypeReal& zVariance)
: IElement_Sub8(NEvaluator::kVT_Emitter, NEvaluator::kET_VEPlaneWithVariance, center, speed, xRange,
                zRange, xSections, xVariance, zSections, zVariance)
, mRotation(CParticleMath::CreateTransformFromEulerAnglesDeg_ZYX(rotation).BuildMatrix3f())
, mSpreadSin(0.f)
, mSpreadCos(1.f)
, mHasSpread(false) {
  if (spreadAngle != 0.f) {
    const float radians = spreadAngle * skDegreesToRadians;
    mSpreadSin = RoughSinF(radians);
    mSpreadCos = RoughCosF(radians);
    mHasSpread = true;
  }
}

bool CVEPlaneWithVariance::GetValue(const CVarContext& ctx, int frame, CVector3f& position,
                                    CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  float speed = 0.f;
  float xRange = 0.f;
  float zRange = 0.f;
  int xSections = mSections.mCounts[0];
  float xVariance = 0.f;
  int zSections = mSections.mCounts[1];
  float zVariance = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, speed);
  mInput3->GetValue(ctx, frame, xRange);
  mInput4->GetValue(ctx, frame, zRange);
  if (xSections == 0) {
    mInput5->GetValue(ctx, frame, xSections);
  }
  mInput6->GetValue(ctx, frame, xVariance);
  if (zSections == 0) {
    mInput7->GetValue(ctx, frame, zSections);
  }
  mInput8->GetValue(ctx, frame, zVariance);
  xSections = xSections < 2 ? 1 : xSections;
  zSections = zSections < 2 ? 1 : zSections;
  const int index = GetSection(mSections, ctx, zSections * xSections);
  const float xStep = (xRange + xRange) / float(xSections);
  const float xHalf = xStep * 0.5f;
  const float zStep = (zRange + zRange) / float(zSections);
  const float zHalf = zStep * 0.5f;
  const float x =
      xStep * float(index % xSections) + xHalf + GetVariance(ctx, xVariance * xHalf) - xRange;
  const float z =
      zStep * float(index / xSections) + zHalf + GetVariance(ctx, zVariance * zHalf) - zRange;
  const CVector3f place(x, 0.f, z);
  CVector3f direction(0.f, speed, 0.f);
  if (mHasSpread) {
    CVEPlane::ModifyWithSpreadAngle(place, xRange, zRange, mSpreadCos, mSpreadSin, direction,
                                    direction);
  }
  position = center + mRotation * place;
  velocity = mRotation * direction;
  return true;
}

void CVEPlaneWithVariance::FinalizeRef(CBuildContext& ctx) {
  if (mSections.mShuffler.mUsed.mHasId) {
    mSections.mShuffler.mUsed = ctx.FinalizeRef(mSections.mShuffler.mUsed, 0xffff);
  }
  IElement::FinalizeRef(ctx);
}

bool CVEPlaneWithVariance::Compile(CBuildContext& ctx, IElement* parent) {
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
