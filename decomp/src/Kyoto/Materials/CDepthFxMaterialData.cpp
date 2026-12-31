#include "Kyoto/Materials/CDepthFxMaterialData.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"

CDepthFxSceneMaterialData::CDepthFxSceneMaterialData(
    const rstl::ncrc_ptr< CGraphicsTextureToken >& colorDensityMap,
    const rstl::ncrc_ptr< CGraphicsTextureToken >& depthMap)
: CMaterialData(kMDI_DFXS, kMDT_CPLX)
, mColorDensityMap(colorDensityMap)
, mDepthMap(depthMap) {}
CDepthFxSceneMaterialData::~CDepthFxSceneMaterialData() {}

EMaterialDataId CDepthFxSceneMaterialData::GetDataId() { return kMDI_DFXS; }

CDepthFxNodeMaterialData::CDepthFxNodeMaterialData(
    float fogDepth, float param1, const rstl::ncrc_ptr< CGraphicsTextureToken >& depthDensityRamp)
: CMaterialData(kMDI_DFXN, kMDT_CPLX)
, mFogParams(FastReciprocalF(__builtin_fmaxf(fogDepth, 0.0001f)), param1, 0.0f, 0.0f)
, mDepthDensityRamp(depthDensityRamp) {}
CDepthFxNodeMaterialData::~CDepthFxNodeMaterialData() {}
