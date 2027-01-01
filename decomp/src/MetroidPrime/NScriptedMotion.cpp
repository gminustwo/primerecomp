#include "MetroidPrime/NScriptedMotion.hpp"

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCoordinateSpaceBundle.hpp"

namespace NScriptedMotion {
IContext::~IContext() {}

CMovedObject::CMovedObject(const TUniqueId& id, const CTransform4f& xf)
: mInitialTransform(xf)
, mTranslation(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3))
, mRotation(CQuaternion::FromMatrix(xf.GetRotation()))
, mScale(xf.ExtractAxisScale())
, mId(id) {}

CMovedObject::~CMovedObject() {}

CTransform4f CMovedObject::GetCurrentTransform() const { return mRotation.BuildTransform4f(mTranslation, mScale); }

void CMovedObject::SetCurrentTransform(const CTransform4f& xf) {
  mTranslation = CVector3f(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3));
  mRotation = CQuaternion::FromMatrix(xf.GetRotation());
  mScale = xf.ExtractAxisScale();
}

void CMovedObject::ApplyTranslation(const CVector3f& translation) { mTranslation = mTranslation + translation; }

void CMovedObject::ApplyRotation(const CQuaternion& rotation) {
  mRotation = CQuaternion::Multiply(rotation, mRotation);
}

void CMovedObject::ApplyScale(const CVector3f& scale) {
  mScale = CVector3f(mScale.GetX() * scale.GetX(), mScale.GetY() * scale.GetY(), mScale.GetZ() * scale.GetZ());
}

SDriveTypeBundle SDriveTypeBundle::CreateFromDriveType(EDriveType type) {
  return SDriveTypeBundle(type == kDT_Parent ? kDT_Parent : kDT_Self, false);
}

SActionResult SActionResult::operator&&(const SActionResult& other) const {
  SActionResult result;
  result.x0_ = x0_ && other.x0_;
  result.x1_ = x1_ && other.x1_;
  return result;
}

SActionResult SActionResult::operator||(const SActionResult& other) const {
  SActionResult result;
  result.x0_ = x0_ || other.x0_;
  result.x1_ = x1_ || other.x1_;
  return result;
}

void CombineDirections(rstl::optional_object< EDirection >& to, EDirection other) {
  if (to.valid()) {
    if (*to == other) {
      return;
    }
    other = EDirection(-1);
  }
  to = other;
}

void CombineDirections(rstl::optional_object< EDirection >& to, const rstl::optional_object< EDirection >& other) {
  if (other.valid()) {
    CombineDirections(to, *other);
  }
}

const SDriveTypeBundle& DecayDriveTypeBundle(const SDriveTypeBundle& drive) {
  if (drive.mType == kDT_Parent) {
    static const SDriveTypeBundle sDecayed(kDT_Parent, true);
    return sDecayed;
  }
  return drive;
}

CTransform4f evaluate_coordinate_space(IContext& context, const SLdrScriptedMotionCoordinateSpaceBundle& space,
                                       const CMovedObject& object) {
  switch (space.mScriptedMotionCoordinateSpace) { // names of the values aren't known
  case 1:
    return object.GetCurrentTransform();
  case 2:
    return context.EvaluateTargetTransform(space);
  default:
    return CTransform4f::skIdentity;
  }
}
} // namespace NScriptedMotion
