#include "Kyoto/Graphics/CBakedLightingContextSceneNode.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/IBakedLightingProbeStorage.hpp"

// The name is a guess.
static inline CAABox build_storage(CBakedLightingDataStorage* storage) {
  if (storage != nullptr) {
    storage->BuildRenderThreadResources();
    if (const IBakedLightingProbeStorage* const probes = storage->GetBakedLightingProbeStorage()) {
      return probes->GetLightProbeWorldBounds();
    }
  }
  return CAABox::skInvertedBox;
}

CBakedLightingContextSceneNode::CBakedLightingContextSceneNode(
    CScene& scene, TNodeId id, const CBakedLightingContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CBakedLightingContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data)
, mStorage(createData.mStorage)
, mWholeZone(createData.mWholeZone)
, mZoneBounds(createData.mZoneBounds)
, mStorageBounds(build_storage(mStorage.get()))
, mModulationColor(createData.mModulationColor)
, mPriority(createData.mPriority) {
  if (mActive) {
    RegisterContextNode(scene);
  }
  CBakedLightingManager* const manager = scene.GetBakedLightingManager();
  if (!manager->IsProbeTextureInitialized()) {
    manager->InitializeProbeTextureFromNode(*this);
  }
}

void CBakedLightingContextSceneNode::RegisterContextNode(CScene& scene) {
  mHandle = scene.GetBakedLightingManager()->RegisterContextNode(*this);
}

CBakedLightingContextSceneNode::~CBakedLightingContextSceneNode() {}

const CBakedLightingDataStorage* CBakedLightingContextSceneNode::GetStorage() const { return mStorage.get(); }

const CAABox& CBakedLightingContextSceneNode::GetLightProbeZoneBounds() const { return mZoneBounds; }

const CAABox& CBakedLightingContextSceneNode::GetLightProbeStorageBounds() const { return mStorageBounds; }

const CColor4f& CBakedLightingContextSceneNode::GetBakedLightingModulationColor() const { return mModulationColor; }

void CBakedLightingContextSceneNode::RemovedFromScene(CScene& scene) {
  if (mHandle.valid()) {
    UnRegisterContextNode(scene);
  }
}

void CBakedLightingContextSceneNode::UnRegisterContextNode(CScene& scene) {
  scene.GetBakedLightingManager()->UnRegisterContextNode(*mHandle);
  mHandle.clear();
}

void CBakedLightingContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    const CBakedLightingContextSceneNodeData* const data =
        static_cast< const CBakedLightingContextSceneNodeData* >(mData.get());
    mPriority = data->mPriority;
    mModulationColor = data->mModulationColor;
    if (!mHandle.valid()) {
      RegisterContextNode(scene);
    }
  } else if (mHandle.valid()) {
    UnRegisterContextNode(scene);
  }
}
