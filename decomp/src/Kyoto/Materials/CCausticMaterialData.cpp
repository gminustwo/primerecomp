#include "Kyoto/Materials/CCausticMaterialData.hpp"

SCausticDataPOD::SCausticDataPOD()
: x0_(CVector4f::skZeroVector)
, x10_(CVector4f::skZeroVector)
, x20_(CVector4f::skZeroVector)
, x30_(CVector4f::skZeroVector)
, x40_(CVector4f::skZeroVector)
, x50_(CVector4f::skZeroVector) {}

CCausticMaterialData::CCausticMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX), mTexture(nullptr) {}

bool CCausticMaterialData::IsReady() const { return mTexture != nullptr && mTexture->IsReady(); }
