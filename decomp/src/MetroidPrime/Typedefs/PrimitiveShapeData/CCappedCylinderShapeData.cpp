#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCappedCylinderShapeData.hpp"

#include "MetroidPrime/CEulerAngles.hpp"

static inline CRelAngle Degrees(float degrees) { return CRelAngle::FromRadians(degrees * (CMath::skPi / 180.f)); }

static inline CCappedCylinderShape BuildShape(const SLdrCappedCylinderShapeData& data) {
  CTransform4f xf = CTransform4f::skIdentity;
  xf.SetRotation(CEulerAngles::ToTransform4f(
      CEulerAngles::FromPitchRollYaw(Degrees(data.mRotation.GetX()), Degrees(data.mRotation.GetZ()),
                                     Degrees(data.mRotation.GetY()), CEulerAngles::kRO_PitchYawRoll),
      CVector3f::skZeroVector));
  xf.SetTranslation(data.mOffset);
  return CCappedCylinderShape(CVector3f::skUpVector * data.mLength * 0.5f,
                              CVector3f::skDownVector * data.mLength * 0.5f, xf, data.mRadius,
                              IPrimitiveShape::EOffsetSpace(data.mLocalOffset));
}

CCappedCylinderShapeData::CCappedCylinderShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPrimitiveShapeData(properties), mShape(BuildShape(GetData())) {}

CCappedCylinderShapeData::~CCappedCylinderShapeData() {}

TYPEDEF_CLASS_SOURCE(CappedCylinderShapeData, 0x06c7e0ae)
TYPEDEF_CLASS_BUILDS(CappedCylinderShapeData, PrimitiveShapeData)

CCappedCylinderShapeData::CCappedCylinderShapeData(const CCappedCylinderShape& shape)
: IPrimitiveShapeData(rstl::rc_ptr< STypedefInterfaceProperties >()), mShape(shape) {}
