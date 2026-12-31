#include "Kyoto/Materials/CFogShapeMaterialData.hpp"

#include "Kyoto/Math/CColor4f.hpp"

CFogShapeMaterialData::CFogShapeMaterialData(EMaterialDataId id)
: CFogShapeMaterialData(id, rstl::ncrc_ptr< CGraphicsTextureToken >(),
                        rstl::ncrc_ptr< CGraphicsTextureToken >(), CColor4f(0.0f, 0.0f, 0.0f, 0.0f),
                        1.0f, CVector4f(0.0f, 0.0f, 0.0f, 0.0f)) {}

CFogShapeMaterialData::CFogShapeMaterialData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& depthDensityRamp,
    const rstl::ncrc_ptr< CGraphicsTextureToken >& colorRamp, const CColor4f& fogColor,
    float inverseFogDepth, const CVector4f& colorRampTransform)
: CMaterialData(id, kMDT_CPLX)
, mDepthDensityRamp(depthDensityRamp)
, mColorRamp(colorRamp)
, mFogParams(fogColor.GetRed(), fogColor.GetGreen(), fogColor.GetBlue(), inverseFogDepth)
, mColorRampParams(colorRampTransform) {}

CFogShapeMaterialData::~CFogShapeMaterialData() {}

void CFogShapeMaterialData::SetColorRampTransform(const CVector4f& transform) {
  mColorRampParams = transform;
}

const CGraphicsTextureToken* CFogShapeMaterialData::GetDepthDensityRampTexture() const {
  return mDepthDensityRamp.get();
}
const CGraphicsTextureToken* CFogShapeMaterialData::GetColorRampTexture() const {
  return mColorRamp.get();
}
const CVector4f& CFogShapeMaterialData::GetFogParams() const { return mFogParams; }
const CVector4f& CFogShapeMaterialData::GetColorRampParams() const { return mColorRampParams; }
float CFogShapeMaterialData::GetInverseFogDepth() const { return mFogParams.GetW(); }
