#include "Kyoto/Materials/CSimpleShadowMaterialData.hpp"

CSimpleShadowMaterialData::CSimpleShadowMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX)
, mVertexClipBounds(-1.0f, -1.0f, 1.0f, 1.0f)
, mTexcoordClipBounds(0.0f, 0.0f, 1.0f, 1.0f) {}

const CVector4f& CSimpleShadowMaterialData::GetVertexClipBounds() const {
  return mVertexClipBounds;
}
void CSimpleShadowMaterialData::SetVertexClipBounds(const CVector4f& bounds) {
  mVertexClipBounds = bounds;
}
const CVector4f& CSimpleShadowMaterialData::GetTexcoordClipBounds() const {
  return mTexcoordClipBounds;
}
void CSimpleShadowMaterialData::SetTexcoordClipBounds(const CVector4f& bounds) {
  mTexcoordClipBounds = bounds;
}

CProjectedSimpleShadowMaterialData::CProjectedSimpleShadowMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX)
, mShadowBounds(CAABox::skInvertedBox)
, mOpacityMax(1.0f)
, mOpacityAttenuation(SLightDistanceAttenuation::None())
, mSizeScaleMin(0.0f)
, mSizeScaleAttenuation(SLightDistanceAttenuation::None()) {}

const CAABox& CProjectedSimpleShadowMaterialData::GetShadowBounds() const { return mShadowBounds; }
void CProjectedSimpleShadowMaterialData::SetShadowBounds(const CAABox& bounds) {
  mShadowBounds = bounds;
}
float CProjectedSimpleShadowMaterialData::GetOpacityMax() const { return mOpacityMax; }
void CProjectedSimpleShadowMaterialData::SetOpacityMax(float opacity) { mOpacityMax = opacity; }
const SLightDistanceAttenuation& CProjectedSimpleShadowMaterialData::GetOpacityAttenuation() const {
  return mOpacityAttenuation;
}
void CProjectedSimpleShadowMaterialData::SetOpacityAttenuation(
    const SLightDistanceAttenuation& attenuation) {
  mOpacityAttenuation = attenuation;
}
float CProjectedSimpleShadowMaterialData::GetSizeScaleMin() const { return mSizeScaleMin; }
void CProjectedSimpleShadowMaterialData::SetSizeScaleMin(float scale) { mSizeScaleMin = scale; }
const SLightDistanceAttenuation&
CProjectedSimpleShadowMaterialData::GetSizeScaleAttenuation() const {
  return mSizeScaleAttenuation;
}
void CProjectedSimpleShadowMaterialData::SetSizeScaleAttenuation(
    const SLightDistanceAttenuation& attenuation) {
  mSizeScaleAttenuation = attenuation;
}
