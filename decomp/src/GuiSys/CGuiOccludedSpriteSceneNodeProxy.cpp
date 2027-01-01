#include "GuiSys/CGuiOccludedSpriteSceneNodeProxy.hpp"

#include "GuiSys/CGuiOccludedSpriteSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"

CGuiOccludedSpriteSceneNodeCreateData::CGuiOccludedSpriteSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                                             uint maxInstances)
: CRenderSceneNodeCreateData(data), mMaxInstances(maxInstances) {}

CGuiOccludedSpriteSceneNodeData::CGuiOccludedSpriteSceneNodeData(uint maxInstances) {
  mInstances.reserve(maxInstances);
  mActive = true;
}

CGuiOccludedSpriteSceneNodeProxy*
CGuiOccludedSpriteSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const CGuiOccludedSpriteSceneNodeCreateData& createData, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CGuiOccludedSpriteSceneNode, CGuiOccludedSpriteSceneNodeCreateData,
                                                    CGuiOccludedSpriteSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CGuiOccludedSpriteSceneNodeData > data =
      rstl::make_ncrc_ptr< CGuiOccludedSpriteSceneNodeData >(createData.mMaxInstances);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CGuiOccludedSpriteSceneNodeProxy(scene, builder, data, createData, active);
}

CGuiOccludedSpriteSceneNodeProxy::~CGuiOccludedSpriteSceneNodeProxy() {}

CGuiOccludedSpriteSceneNodeProxy::CGuiOccludedSpriteSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CGuiOccludedSpriteSceneNodeData >& data,
    const CGuiOccludedSpriteSceneNodeCreateData& createData, bool active)
: CRenderSceneNodeProxy(scene, builder, data, CTransform4f::skIdentity, active) {
  mInstances.reserve(createData.mMaxInstances);
  mResults.reserve(createData.mMaxInstances);
}

void CGuiOccludedSpriteSceneNodeProxy::AddOcclusionInstance(const TUniqueId& id, const CVector3f& position,
                                                            const CVector2f& size, bool visible) {
  if (mInstances.size() < mInstances.capacity()) {
    mInstances.push_back(NGuiOccludedSprite::SOcclusionInstance(id, position, size, visible));
  }
}

bool CGuiOccludedSpriteSceneNodeProxy::IsObjectVisible(const TUniqueId& id) const {
  for (const NGuiOccludedSprite::SOcclusionInstance& instance : mResults) {
    if (instance.mId == id) {
      return instance.mInReach && instance.mVisible;
    }
  }
  return false;
}

bool CGuiOccludedSpriteSceneNodeProxy::IsObjectVisibleToRender(const TUniqueId& id) const {
  for (const NGuiOccludedSprite::SOcclusionInstance& instance : mResults) {
    if (instance.mId == id) {
      return instance.mVisible;
    }
  }
  return false;
}

void CGuiOccludedSpriteSceneNodeProxy::UpdateVisible(const TUniqueId& id, bool inReach, bool visible) {
  for (NGuiOccludedSprite::SOcclusionInstance& instance : mResults) {
    if (instance.mId == id) {
      instance.mInReach = inReach;
      if (visible) {
        instance.mVisible = true;
      }
    }
  }
}

void CGuiOccludedSpriteSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  CGuiOccludedSpriteSceneNodeData& data = static_cast< CGuiOccludedSpriteSceneNodeData& >(*GetSharedData());
  mInstances.swap(data.mInstances);
  mInstances.swap(mResults);
  mInstances.clear();
}

NGuiOccludedSprite::SOcclusionInstance::SOcclusionInstance(const TUniqueId& id, const CVector3f& position,
                                                           const CVector2f& size, bool visible)
: mId(id), mPosition(position), mSize(size), mInReach(false), mVisible(visible) {}

CGuiOccludedSpriteSceneNodeData::~CGuiOccludedSpriteSceneNodeData() {}
