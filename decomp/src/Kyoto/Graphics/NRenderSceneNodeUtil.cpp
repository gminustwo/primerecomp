#include "Kyoto/Graphics/NRenderSceneNodeUtil.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

SRenderMaterialOverrideData::SRenderMaterialOverrideData(const SRenderMaterialOverrideData& other)
: mTextures(other.mTextures), mColors(other.mColors), mOthers(other.mOthers) {}

namespace NRenderSceneNodeUtil {
CMaterialInstanceData* build_material_instance_data_from_overrides(IObjectStore& store,
                                                                   const SRenderMaterialOverrideData& overrides,
                                                                   const CObjectId& requester) {
  if (overrides.mTextures.size() + overrides.mColors.size() + overrides.mOthers.size() == 0) {
    return nullptr;
  }
  CMaterialInstanceDataBuilder builder;
  for (int i = 0; i < overrides.mTextures.size(); ++i) {
    const SRenderMaterialOverrideData::STexture& texture = overrides.mTextures[i];
    const CToken token = store.GetObj(CObjectTag('TXTR', texture.mTexture, requester, nullptr));
    builder.AddTextureToken(texture.mId, TCachedToken< CGraphicsTextureToken >(token),
                            STextureUsageInfo::WithCustomTexCoordIndex(texture.mTexCoordIndex));
  }
  for (int i = 0; i < overrides.mColors.size(); ++i) {
    builder.AddColor(overrides.mColors[i].mId, overrides.mColors[i].mColor);
  }
  for (int i = 0; i < overrides.mOthers.size(); ++i) {
    overrides.mOthers[i]->AddTo(builder);
  }
  return builder.Finalize(skUnknownMaterialId, TMaterialFlags()).release();
}
} // namespace NRenderSceneNodeUtil
