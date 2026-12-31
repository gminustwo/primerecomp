#include "Kyoto/Math/IPrimitiveShape.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "MetroidPrime/CEulerAngles.hpp"

CSphereShape::CSphereShape(CInputStream& in) : mRadius(in.ReadReal32()), mOffset(in), mLocalOffset(in.ReadBool()) {}

CSphereShape::CSphereShape(float radius, const CVector3f& offset, EOffsetSpace space)
: mRadius(radius), mOffset(offset), mLocalOffset(space == kOS_Local) {}

void CSphereShape::PutTo(COutputStream& out) const {
  out.WriteReal32(mRadius);
  mOffset.PutTo(out);
  out.WriteBool(mLocalOffset);
}

CAABox CSphereShape::BuildBounds() const {
  return CAABox(CVector3f(mOffset.GetX() - mRadius, mOffset.GetY() - mRadius, mOffset.GetZ() - mRadius),
                CVector3f(mRadius + mOffset.GetX(), mRadius + mOffset.GetY(), mRadius + mOffset.GetZ()));
}

CBoxShape::CBoxShape(CInputStream& in) : mOffset(in), mMin(in), mMax(in), mLocalOffset(in.ReadBool()) {}

CBoxShape::CBoxShape(const CVector3f& offset, const CVector3f& min, const CVector3f& max, EOffsetSpace space)
: mOffset(offset), mMin(min), mMax(max), mLocalOffset(space == kOS_Local) {}

void CBoxShape::PutTo(COutputStream& out) const {
  mOffset.PutTo(out);
  mMin.PutTo(out);
  mMax.PutTo(out);
  out.WriteBool(mLocalOffset);
}

CAABox CBoxShape::BuildBounds() const { return CAABox(mMin + mOffset, mOffset + mMax); }

CAABoxShape::CAABoxShape(CInputStream& in) : CBoxShape(in) {}

CAABoxShape::CAABoxShape(const CVector3f& offset, const CVector3f& min, const CVector3f& max, EOffsetSpace space)
: CBoxShape(offset, min, max, space) {}

COBBoxShape::COBBoxShape(CInputStream& in) : mBox(in), mLocalOffset(in.ReadBool()) {}

static inline CRelAngle Degrees(float degrees) { return CRelAngle::FromRadians(degrees * (CMath::skPi / 180.f)); }

COBBoxShape::COBBoxShape(const CVector3f& offset, const CVector3f& rotation, const CVector3f& size, EOffsetSpace space)
: mBox(CEulerAngles::ToTransform4f(
           CEulerAngles::FromPitchRollYaw(Degrees(rotation.GetX()), Degrees(rotation.GetZ()), Degrees(rotation.GetY()),
                                          CEulerAngles::kRO_PitchYawRoll),
           offset),
       size * 0.5f)
, mLocalOffset(space == kOS_Local) {}

void COBBoxShape::PutTo(COutputStream& out) const {
  mBox.PutTo(out);
  out.WriteBool(mLocalOffset);
}

CAABox COBBoxShape::BuildBounds() const { return mBox.CalculateAABox(); }

CCapsuleShape::CCapsuleShape(CInputStream& in) : mCapsule(in), mTransform(in), mLocalOffset(in.ReadBool()) {}

CCapsuleShape::CCapsuleShape(const CVector3f& a, const CVector3f& b, const CTransform4f& xf, float radius,
                             EOffsetSpace space)
: mCapsule(a, b, radius), mTransform(xf), mLocalOffset(space == kOS_Local) {}

void CCapsuleShape::PutTo(COutputStream& out) const {
  mCapsule.PutTo(out);
  mTransform.PutTo(out);
  out.WriteBool(mLocalOffset);
}

CAABox CCapsuleShape::BuildBounds() const { return mCapsule.CalculateAABox(mTransform); }

CCappedCylinderShape::CCappedCylinderShape(CInputStream& in)
: mCylinder(in), mTransform(in), mLocalOffset(in.ReadBool()) {}

CCappedCylinderShape::CCappedCylinderShape(const CVector3f& a, const CVector3f& b, const CTransform4f& xf, float radius,
                                           EOffsetSpace space)
: mCylinder(CCappedCylinder::FromEndPoints(a, b, radius)), mTransform(xf), mLocalOffset(space == kOS_Local) {}

void CCappedCylinderShape::PutTo(COutputStream& out) const {
  mCylinder.PutTo(out);
  mTransform.PutTo(out);
  out.WriteBool(mLocalOffset);
}

CAABox CCappedCylinderShape::BuildBounds() const {
  return mCylinder.GetTransformedCylinder(mTransform).CalculateAABox();
}
