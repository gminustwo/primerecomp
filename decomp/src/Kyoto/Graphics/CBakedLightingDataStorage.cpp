#include "Kyoto/Graphics/CBakedLightingDataStorage.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"

CBakedLightingDataStorage::CBakedLightingDataStorage(
    const rstl::optional_object< CToken >& texture, rstl::single_ptr< IBakedLightingProbeStorage >&& probes)
: mTexture(texture), mProbes(rstl::move(probes)) {}

CBakedLightingDataStorage::~CBakedLightingDataStorage() {}

void CBakedLightingDataStorage::BuildRenderThreadResources() {
  if (mTexture.valid()) {
    TCachedToken< CGraphicsTextureToken > texture(*mTexture);
    mTextureMaterial = rstl::single_ptr< CMaterialInstanceData_MaterialDataInterface >(
        NEW TMaterialInstanceData_TypedSingle< CMaterialTextureTokenData >(
            skUnknownMaterialId, TMaterialFlags(),
            EMaterialDataId(0x17), texture));
  }
}

const CMaterialInstanceData_MaterialDataInterface* CBakedLightingDataStorage::GetBakedLightingTextureMtrl() const {
  return mTextureMaterial.get();
}

IBakedLightingProbeStorage* CBakedLightingDataStorage::BakedLightingProbeStorage() { return mProbes.get(); }

const IBakedLightingProbeStorage* CBakedLightingDataStorage::GetBakedLightingProbeStorage() const {
  return mProbes.get();
}
