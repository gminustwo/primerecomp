#include "Kyoto/Audio/NAxalAcoustics.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "rstl/algorithm.hpp"

namespace NAxal {

// From 0 at both ends to 1 at the fade distance from them. The name is a guess: always inlined.
static inline float CalculatePenetration(float value, float min, float max, float fadeDistance) {
  if (min <= value && value <= max) {
    if (!(fadeDistance > 1.1920929e-7f)) {
      return 1.f;
    }
    const float toMin = value - min;
    const float toMax = max - value;
    return CMath::Clamp(0.f, (toMax < toMin ? toMax : toMin) / fadeDistance, 1.f);
  }
  return 0.f;
}

void SAcousticBounds::AddCollisionShape(const SAcousticShape& shape) {
  mCollisionShapes.reserve(mCollisionShapes.size() + 1);
  mCollisionShapes.push_back(shape);
}

void SAcousticBounds::AddCollisionShapes(const rstl::vector< SAcousticShape >& shapes) {
  mCollisionShapes.reserve(mCollisionShapes.size() + shapes.size());
  for (const SAcousticShape& shape : shapes) {
    mCollisionShapes.push_back(shape);
  }
}

void SAcousticBounds::AddUsageShape(const SAcousticShape& shape) {
  mUsageShapes.reserve(mUsageShapes.size() + 1);
  mUsageShapes.push_back(shape);
}

void SAcousticBounds::AddUsageShapes(const rstl::vector< SAcousticShape >& shapes) {
  mUsageShapes.reserve(mUsageShapes.size() + shapes.size());
  for (const SAcousticShape& shape : shapes) {
    mUsageShapes.push_back(shape);
  }
}

const SAcousticShape* SAcousticBounds::FindCollisionShape(const CVector3f& point) const {
  for (const SAcousticShape& shape : mCollisionShapes) {
    if (shape.IsPointInside(point)) {
      return &shape;
    }
  }
  return nullptr;
}

const SAcousticShape* SAcousticBounds::FindUsageShape(const CVector3f& point) const {
  for (const SAcousticShape& shape : mUsageShapes) {
    if (shape.IsPointInside(point)) {
      return &shape;
    }
  }
  return nullptr;
}

float SAcousticBounds::GetFadeForPosition(const CVector3f& point) const {
  if (mMode == kM_Everywhere) {
    return 1.f;
  }
  if (mMode != kM_Shapes) {
    return 0.f;
  }

  float fade = 0.f;
  if (mFadeDistance.valid()) {
    for (const SAcousticShape& shape : mUsageShapes) {
      if (shape.IsPointInside(point)) {
        fade = rstl::max_val(shape.GetPenetration(point, *mFadeDistance), fade);
      }
    }
  } else if (mFadeSpline.valid()) {
    const CMayaSpline& spline = mFadeSpline->mSpline;
    for (const SAcousticShape& shape : mUsageShapes) {
      if (!shape.IsPointInside(point)) {
        continue;
      }
      const CVector3f distance = shape.NormalizedDistanceInside(point, shape.GetExtents());
      float shapeFade = 1.f;
      if (spline.GetKnotCount() != 0) {
        switch (mFadeSpline->mType) {
        case kBST_Up:
          shapeFade = spline.EvaluateAt(distance.GetY(), nullptr);
          break;
        case kBST_Down:
          shapeFade = spline.EvaluateAt(-distance.GetY(), nullptr);
          break;
        case kBST_Left:
          shapeFade = spline.EvaluateAt(distance.GetX(), nullptr);
          break;
        case kBST_Right:
          shapeFade = spline.EvaluateAt(-distance.GetX(), nullptr);
          break;
        default:
          shapeFade = 0.f;
          break;
        }
      }
      fade = rstl::max_val(shapeFade, fade);
    }
  } else if (FindUsageShape(point) != nullptr) {
    fade = 1.f;
  }
  return fade;
}

bool SAcousticShape::IsPointInside(const CVector3f& point) const {
  switch (mType) {
  case kT_AABox:
    return mAABox.PointInside(point);
  case kT_OBBox:
    return mBox.PointInside(point);
  case kT_Sphere:
    return (mSphere.GetCenter() - point).MagSquared() <= mSphere.GetRadius() * mSphere.GetRadius();
  case kT_CappedCylinder:
    return mCylinder.PointInside(point);
  case kT_Capsule:
    return mCapsule.PointInside(point);
  default:
    return false;
  }
}

float SAcousticShape::GetPenetration(const CVector3f& point, const CVector3f& fadeDistance) const {
  if (!IsPointInside(point)) {
    return 0.f;
  }
  if (close_enough(fadeDistance, CVector3f::skZeroVector, 0.0001f)) {
    return 1.f;
  }

  switch (mType) {
  case kT_AABox: {
    const CVector3f& min = mAABox.GetMinPoint();
    const CVector3f& max = mAABox.GetMaxPoint();
    const float x = CalculatePenetration(point.GetX(), min.GetX(), max.GetX(), fadeDistance.GetX());
    const float y = CalculatePenetration(point.GetY(), min.GetY(), max.GetY(), fadeDistance.GetY());
    const float z = CalculatePenetration(point.GetZ(), min.GetZ(), max.GetZ(), fadeDistance.GetZ());
    return rstl::min_val(rstl::min_val(y, z), x);
  }
  case kT_OBBox:
  case kT_CappedCylinder:
  case kT_Capsule: {
    const CVector3f local = mBox.GetTransform().TransposeRotate(point - mBox.GetTransform().GetTranslation());
    const CVector3f& size = mBox.GetSize();
    const float x = CalculatePenetration(local.GetX(), -size.GetX(), size.GetX(), fadeDistance.GetX());
    const float y = CalculatePenetration(local.GetY(), -size.GetY(), size.GetY(), fadeDistance.GetY());
    const float z = CalculatePenetration(local.GetZ(), -size.GetZ(), size.GetZ(), fadeDistance.GetZ());
    return rstl::min_val(rstl::min_val(y, z), x);
  }
  case kT_Sphere: {
    const float distance = mSphere.GetRadius() - (point - mSphere.GetCenter()).Magnitude();
    return distance > 0.f ? distance / fadeDistance.GetX() : 0.f;
  }
  default:
    return 0.f;
  }
}

void SReverbI3DL2Properties::ClampValues() {
  mRoom = CMath::Clamp(-10000.f, mRoom, 0.f);
  mRoomHF = CMath::Clamp(-10000.f, mRoomHF, 0.f);
  mDecayTime = CMath::Clamp(0.1f, mDecayTime, 20.f);
  mDecayHFRatio = CMath::Clamp(0.1f, mDecayHFRatio, 2.f);
  mReflections = CMath::Clamp(-10000.f, mReflections, 0.f);
  mReflectionsDelay = CMath::Clamp(0.f, mReflectionsDelay, 0.3f);
  mReverb = CMath::Clamp(-10000.f, mReverb, 2000.f);
  mReverbDelay = CMath::Clamp(0.f, mReverbDelay, 0.1f);
  mDiffusion = CMath::Clamp(0.f, mDiffusion, 100.f);
  mDensity = CMath::Clamp(0.f, mDensity, 100.f);
  mHFReference = CMath::Clamp(20.f, mHFReference, 20000.f);
}

SDelayProperties::SDelayProperties(SDelayProperties&& other) = default;

SReverbI3DL2Properties::SReverbI3DL2Properties() = default;

SCompressorProperties::SCompressorProperties(SCompressorProperties&& other) = default;

SAcousticShape::SAcousticShape()
: mType(kT_None), mBox(CTransform4f::skIdentity, CVector3f::skZeroVector) {}

SAcousticShape::SAcousticShape(const COBBox& box) : mType(kT_OBBox), mBox(box) {}

SAcousticShape::SAcousticShape(const CAABox& box, const CTransform4f& xf)
: mType(kT_AABox), mBox(COBBox::FromAABox(box, xf)), mAABox(box) {}

SAcousticShape::SAcousticShape(const CSphere& sphere, const CTransform4f& xf)
: mType(kT_Sphere), mBox(COBBox::FromAABox(sphere.CalculateAABox(), xf)), mSphere(sphere) {}

SAcousticShape::SAcousticShape(const CCappedCylinder& cylinder)
: mType(kT_CappedCylinder), mBox(cylinder.CalculateOBBox()), mCylinder(cylinder) {}

SAcousticShape::SAcousticShape(const CCapsule& capsule)
: mType(kT_Capsule), mBox(capsule.CalculateOBBox()), mCapsule(capsule) {}

float SAcousticShape::GetProgression(const CVector3f& point) const {
  switch (mType) {
  case kT_OBBox:
  case kT_Sphere:
  case kT_CappedCylinder:
  case kT_Capsule: {
    const CTransform4f& xf = mBox.GetTransform();
    const float distance = CVector3f::Dot(xf.GetColumn(2), point - xf.GetTranslation());
    return CMath::Clamp(0.f, distance / mBox.GetSize().GetZ() * 0.5f + 0.5f, 1.f);
  }
  case kT_AABox: {
    // Neither end of the box is 1 here, and it comes back down past the middle.
    const float max = mAABox.GetMaxPoint().GetZ();
    return CMath::Clamp(
        0.f, CalculatePenetration(point.GetZ(), mAABox.GetMinPoint().GetZ(), max, max + max), 1.f);
  }
  default:
    return 0.f;
  }
}

CVector3f SAcousticShape::NormalizedDistanceInside(const CVector3f& point,
                                                   const CVector3f& fadeDistance) const {
  if (!IsPointInside(point)) {
    return CVector3f::skZeroVector;
  }
  if (close_enough(fadeDistance, CVector3f::skZeroVector, 0.0001f)) {
    return CVector3f::skOneVector;
  }

  switch (mType) {
  case kT_AABox: {
    const CVector3f& min = mAABox.GetMinPoint();
    const CVector3f& max = mAABox.GetMaxPoint();
    return CVector3f(
        CalculatePenetration(point.GetX(), min.GetX(), max.GetX(), fadeDistance.GetX()),
        CalculatePenetration(point.GetY(), min.GetY(), max.GetY(), fadeDistance.GetY()),
        CalculatePenetration(point.GetZ(), min.GetZ(), max.GetZ(), fadeDistance.GetZ()));
  }
  case kT_Sphere: {
    const float distance = mSphere.GetRadius() - (point - mSphere.GetCenter()).Magnitude();
    const float penetration = distance > 0.f ? distance / fadeDistance.GetX() : 0.f;
    return CVector3f(penetration, penetration, penetration);
  }
  default: {
    const CVector3f local = mBox.GetTransform().TransposeRotate(point - mBox.GetTransform().GetTranslation());
    const CVector3f& size = mBox.GetSize();
    return CVector3f(
        CalculatePenetration(local.GetX(), -size.GetX(), size.GetX(), fadeDistance.GetX()),
        CalculatePenetration(local.GetY(), -size.GetY(), size.GetY(), fadeDistance.GetY()),
        CalculatePenetration(local.GetZ(), -size.GetZ(), size.GetZ(), fadeDistance.GetZ()));
  }
  }
}

} // namespace NAxal
