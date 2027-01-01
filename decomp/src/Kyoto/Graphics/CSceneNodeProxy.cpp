#include "Kyoto/Graphics/CSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"

CSceneNodeProxy::~CSceneNodeProxy() { OnDelete(); }

void CSceneNodeProxy::OnDelete() {
  if (mScene.get() != nullptr) {
    mScene->DestroySceneNode(*this);
    mScene.reset();
  }
}

void CSceneNodeProxy::__SetSceneActive(bool active) {
  if (mSceneActive == active) {
    return;
  }
  mSceneActive = active;
  if (!mInSyncList && mSceneActive && mActive) {
    mScene->AddSyncNode(*this);
    mInSyncList = true;
  }
}

void CSceneNodeProxy::SetActive(bool active) {
  if (mActive == active) {
    return;
  }
  mActive = active;
  if (!mInSyncList && mSceneActive && mActive) {
    mScene->AddSyncNode(*this);
    mInSyncList = true;
  }
}

void CSceneNodeProxy::SendMsg(const CSceneNodeMsg& msg) { mScene->DeliverSceneNodeMsg(mNode, msg); }

void CSceneNodeProxy::__SyncToTransferBin() {
  PushTransferData();
  if (!mSceneActive || !mActive) {
    mScene->RemoveSyncNode(*this);
    mInSyncList = false;
  }
}

CSceneNodeProxy::CSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder, bool active)
: mScene(scene), mSceneActive(true), mActive(active), mInSyncList(false) {
  mSceneActive = scene->IsActive();
  mNode = scene->BuildSceneNode(*this, builder);
  if (mSceneActive && mActive) {
    scene->AddSyncNode(*this);
    mInSyncList = true;
  }
}

uchar CSceneNodeProxy::GetSceneGroupId() const { return mScene->GetGroupId(); }
