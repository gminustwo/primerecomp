#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"

CRenderSceneNodeProxy::~CRenderSceneNodeProxy() {}

CRenderSceneNodeProxy::CRenderSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                             const rstl::ncrc_ptr< CRenderSceneNodeData >& data,
                                             const CTransform4f& xf, bool active)
: CSceneNodeProxy(scene, builder, active)
, mData(data)
, mTransform(xf)
, x90_(data->mDrawFlags.GetBits())
, x92_(0)
, mGroupId(GetSceneGroupId()) {}

void CRenderSceneNodeProxy::SetGroupId(uchar id) { mGroupId = id; }

void CRenderSceneNodeProxy::PushTransferData() {
  mData->mActive = IsActive() && IsSceneActive();
  if (!mData->mActive) {
    return;
  }
  mData->mTransform = mTransform;
  mData->mDrawFlags = TDrawFlags(x90_);
  mData->mListId = x92_;
  mData->mGroupId = mGroupId;
}
