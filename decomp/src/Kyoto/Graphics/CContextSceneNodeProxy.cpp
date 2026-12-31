#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"

CContextSceneNodeProxy::~CContextSceneNodeProxy() {}

CContextSceneNodeProxy::CContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                               const rstl::ncrc_ptr< CContextSceneNodeData >& data, bool active,
                                               ushort priority)
: CSceneNodeProxy(scene, builder, active), mData(data), mPriority(priority) {}

void CContextSceneNodeProxy::PushTransferData() {
  mData->mActive = IsActive() && IsSceneActive();
  if (!mData->mActive) {
    return;
  }
  mData->mListId = mPriority;
  mData->xb_ = GetSceneGroupId();
}
