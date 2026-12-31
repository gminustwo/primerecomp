#include "Kyoto/Graphics/CLightShaftsContextSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "rstl/shared_ptr.hpp"

CLightShaftsContextSceneNode::CLightShaftsContextSceneNode(CScene&, TNodeId id,
                                                           const CLightShaftsContextSceneNodeCreateData& createData,
                                                           const rstl::ncrc_ptr< CLightShaftsContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data), mParams(createData) {
  const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(createData.GetStoreId()).lock();
  if (store.get() != nullptr && createData.GetAreaId() != CObjectId::Invalid() &&
      createData.GetTextureId() != CObjectId::Invalid()) {
    const TCachedToken< CGraphicsTextureToken > texture(
        store->GetObj(CObjectTag('TXTR', createData.GetTextureId(), createData.GetAreaId(), nullptr)));
    mLightMaskMaterial = NMaterialSimpleTexture::build_texture_sample_instance(texture);
  }
}

CLightShaftsContextSceneNode::~CLightShaftsContextSceneNode() {}

void CLightShaftsContextSceneNode::PullTransferData(CScene& scene) { CContextSceneNode::PullTransferData(scene); }

const CMaterialInstanceData* CLightShaftsContextSceneNode::GetLightMaskMaterialData() const {
  return mLightMaskMaterial.get() != nullptr && mLightMaskMaterial->IsReady() ? mLightMaskMaterial.get() : nullptr;
}
