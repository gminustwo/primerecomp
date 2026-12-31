#include "Kyoto/Graphics/CCameraSceneNode.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "rstl/new.hpp"

CCameraSceneNode::CCameraSceneNode(const CCameraSceneNodeCreateData&,
                                   const rstl::ncrc_ptr< CCameraSceneNodeData >& data)
: mData(data), mCameraToWorld(CTransform4f::skIdentity), mActive(false) {}

CCameraSceneNode::~CCameraSceneNode() {}

void CCameraSceneNode::PullTransferData(CScene&) {
  mActive = mData->mActive;
  if (mActive) {
    mFlags = mData->mFlags;
    SetCameraToWorldAndProjectionState(mData->mCameraToWorld, mData->mProjectionState);
  }
}

void CCameraSceneNode::SetCameraToWorldAndProjectionState(const CTransform4f& xf,
                                                          const SProjectionState& state) {
  mCameraToWorld = xf;
  mProjectionState = state;
  mFrustum = CGraphicsMath::RebuildFrustumFromState(mCameraToWorld, mProjectionState);
}

CCameraSceneNodeBuilder::CCameraSceneNodeBuilder(const CCameraSceneNodeCreateData& createData,
                                                 const rstl::ncrc_ptr< CCameraSceneNodeData >& data)
: mCreateData(createData), mData(data) {}

CCameraSceneNode* CCameraSceneNodeBuilder::Build() const {
  return NEW CCameraSceneNode(mCreateData, mData);
}

CCameraSceneNodeBuilder::~CCameraSceneNodeBuilder() {}

ISceneNode::EType CCameraSceneNodeBuilder::GetBuilderType() const { return ISceneNode::kT_Camera; }
