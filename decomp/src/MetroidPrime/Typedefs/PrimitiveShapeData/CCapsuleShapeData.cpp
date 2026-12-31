#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"

#include "MetroidPrime/CEulerAngles.hpp"

static inline CRelAngle Degrees(float degrees) { return CRelAngle::FromRadians(degrees * (CMath::skPi / 180.f)); }

static inline CCapsuleShape BuildShape(const SLdrCapsuleShapeData& data) {
  CTransform4f xf = CTransform4f::skIdentity;
  xf.SetRotation(CEulerAngles::ToTransform4f(
      CEulerAngles::FromPitchRollYaw(Degrees(data.mRotation.GetX()), Degrees(data.mRotation.GetZ()),
                                     Degrees(data.mRotation.GetY()), CEulerAngles::kRO_PitchYawRoll),
      CVector3f::skZeroVector));
  xf.SetTranslation(data.mCenter);
  return CCapsuleShape(CVector3f::skUpVector * data.mLength * 0.5f, CVector3f::skDownVector * data.mLength * 0.5f, xf,
                       data.mRadius, IPrimitiveShape::EOffsetSpace(data.mLocalOffset));
}

CCapsuleShapeData::CCapsuleShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPrimitiveShapeData(properties), mShape(BuildShape(GetData())) {}

CCapsuleShapeData::~CCapsuleShapeData() {}

TYPEDEF_CLASS_SOURCE(CapsuleShapeData, 0x32fa4c2d)
TYPEDEF_CLASS_BUILDS(CapsuleShapeData, PrimitiveShapeData)

CCapsuleShapeData::CCapsuleShapeData(const CCapsuleShape& shape)
: IPrimitiveShapeData(rstl::rc_ptr< STypedefInterfaceProperties >()), mShape(shape) {}
