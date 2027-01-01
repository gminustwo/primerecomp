#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"

#include "Kyoto/Math/CTransform4f.hpp"

CAABoxShapeData::CAABoxShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPrimitiveShapeData(properties) {
  const SLdrAABoxShapeData& data = GetData();
  mCenter = data.mCenter;
  mSize = data.mSize;
}

CAABoxShapeData::~CAABoxShapeData() {}

TYPEDEF_CLASS_SOURCE(AABoxShapeData, 0x80da4f71)
TYPEDEF_CLASS_BUILDS(AABoxShapeData, PrimitiveShapeData)

CAABoxShapeData::CAABoxShapeData(const CAABox& box)
: IPrimitiveShapeData(rstl::rc_ptr< STypedefInterfaceProperties >())
, mCenter(box.GetCenterPoint())
, mSize(box.GetMaxPoint() - box.GetMinPoint()) {}

CAABox CAABoxShapeData::ComputeAABox(const SLdrAABoxShapeData& data, const CTransform4f& xf) {
  CVector3f offset = data.mCenter;
  if (data.mLocalOffset) {
    offset = xf.Rotate(offset);
  }
  const CVector3f center = xf.GetColumn(3) + offset;
  const CVector3f half = data.mSize * 0.5f;
  return CAABox(center - half, center + half);
}

CAABox CAABoxShapeData::GetAABox() const {
  const CVector3f half = mSize * 0.5f;
  return CAABox(mCenter - half, mCenter + half);
}
