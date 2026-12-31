#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"

#include "Collision/COBBox.hpp"
#include "MetroidPrime/CEulerAngles.hpp"

static const float skDegreesPerRadian = 180.f / CMath::skPi;

static inline CVector3f GetRotation(const CTransform4f& xf) {
  const CEulerAngles angles = CEulerAngles::FromTransform4f(xf, CEulerAngles::kN_No);
  return CVector3f(angles.GetPitch().AsRadians() * skDegreesPerRadian, angles.GetYaw().AsRadians() * skDegreesPerRadian,
                   angles.GetRoll().AsRadians() * skDegreesPerRadian);
}

COBBoxShapeData::COBBoxShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPrimitiveShapeData(properties) {
  const SLdrOBBoxShapeData& data = GetData();
  mCenter = data.mCenter;
  mRotation = data.mRotation;
  mSize = data.mSize;
}

COBBoxShapeData::~COBBoxShapeData() {}

TYPEDEF_CLASS_SOURCE(OBBoxShapeData, 0xcef3fcf1)
TYPEDEF_CLASS_BUILDS(OBBoxShapeData, PrimitiveShapeData)

COBBoxShapeData::COBBoxShapeData(const COBBox& box)
: IPrimitiveShapeData(rstl::rc_ptr< STypedefInterfaceProperties >())
, mCenter(box.GetTransform().GetColumn(3))
, mRotation(GetRotation(box.GetTransform()))
, mSize(box.GetSize() * 2.f) {}

void COBBoxShapeData::SetOBBox(const COBBox& box) {
  mCenter = box.GetTransform().GetColumn(3);
  mRotation = GetRotation(box.GetTransform());
  mSize = box.GetSize() * 2.f;
}
