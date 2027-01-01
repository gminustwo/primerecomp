#include "Kyoto/Materials/CHeightfieldMaterialData.hpp"

#include "Kyoto/Math/CVector3f.hpp"

SHeightfieldDataPOD::SHeightfieldDataPOD()
: mDimensions(0.1f, 0.0f, 0.0f, 8.0f)
, mUp(CVector3f::skUpVector.GetX(), CVector3f::skUpVector.GetY(), CVector3f::skUpVector.GetZ(),
      1.0f)
, mTransform(CTransform4f::skIdentity) {}

CHeightfieldMaterialData::CHeightfieldMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX) {}
CHeightfieldMaterialData::CHeightfieldMaterialData(EMaterialDataId id,
                                                   const SHeightfieldDataPOD& data)
: CMaterialData(id, kMDT_CPLX), mData(data) {}

bool CHeightfieldMaterialData::IsReady() const { return true; }

CVector4f CHeightfieldMaterialData::MakeDimensionData(float x, float samples, float z, float w) {
  return CVector4f(x, samples - 1.0f >= 0.0f ? 1.0f / samples : 1.0f, z, w);
}
