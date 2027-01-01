#include "Kyoto/Materials/CFogVolumeMaterialData.hpp"

#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Math/CVector3f.hpp"

CFogVolumeMaterialData::CFogVolumeMaterialData(EMaterialDataId id, CToken texture,
                                               const STextureUsageInfo& usage,
                                               const CVector3f& densityScale,
                                               const CVector3f& densityOffset)
: CMaterialData(id, kMDT_CPLX)
, mDensityTexture(
      NEW CMaterialTextureTokenData(id, TCachedToken< CGraphicsTextureToken >(texture), usage))
, mDensityScale(densityScale.GetX(), densityScale.GetY(), densityScale.GetZ(), 1.0f)
, mDensityOffset(densityOffset.GetX(), densityOffset.GetY(), densityOffset.GetZ(), 1.0f)
, mViewToModel(CMatrix4f::skIdentity) {}

CFogVolumeMaterialData::CFogVolumeMaterialData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
    const rstl::rc_ptr< CGraphicsTextureSampler >& sampler, const CVector3f& densityScale,
    const CVector3f& densityOffset)
: CMaterialData(id, kMDT_CPLX)
, mDensityTexture(NEW CMaterialTextureRawData(id, texture, sampler, 0))
, mDensityScale(densityScale.GetX(), densityScale.GetY(), densityScale.GetZ(), 1.0f)
, mDensityOffset(densityOffset.GetX(), densityOffset.GetY(), densityOffset.GetZ(), 1.0f)
, mViewToModel(CMatrix4f::skIdentity) {}

CFogVolumeMaterialData::~CFogVolumeMaterialData() {}

bool CFogVolumeMaterialData::IsReady() const { return mDensityTexture->IsReady(); }
