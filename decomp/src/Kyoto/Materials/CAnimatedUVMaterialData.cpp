#include "Kyoto/Materials/CAnimatedUVMaterialData.hpp"

#include "Kyoto/Basics/CBasics.hpp"

void SAnimUvTransform::CopyFromTransform4f(const CTransform4f& xf) {
  CBasics::FastMemCopy(this, &xf, sizeof(*this));
}
void SAnimUvTransform::MakeIdentity() {
  m[0][0] = 1.0f;
  m[0][1] = 0.0f;
  m[0][2] = 0.0f;
  m[0][3] = 0.0f;
  m[1][0] = 0.0f;
  m[1][1] = 1.0f;
  m[1][2] = 0.0f;
  m[1][3] = 0.0f;
}
float SAnimUvTransform::GetUTranslation() const { return m[0][3]; }

CAnimatedUVMaterialData::CAnimatedUVMaterialData(EMaterialDataId id, EMode mode)
: CMaterialData(id, kMDT_CPLX), mMode(mode) {}
CAnimatedUVMaterialData::~CAnimatedUVMaterialData() {}
