#include "Kyoto/Graphics/CContextSceneNode.hpp"

#include "Kyoto/Graphics/CScene.hpp"

CContextSceneNode::CContextSceneNode(TNodeId id, const CContextSceneNodeCreateData&,
                                     const rstl::ncrc_ptr< CContextSceneNodeData >& data)
: mData(data), mId(id), mActive(false), x2d_(0), mListId(0), mListIndex(0xffff) {}

CContextSceneNode::~CContextSceneNode() {}

void CContextSceneNode::Simulate(CScene&, float) {}

void CContextSceneNode::PullTransferData(CScene& scene) {
  if (mActive == mData->mActive) {
    if (mActive && mListId != mData->mListId) {
      scene.AddContextNodeToList(*this, mData->mListId);
      mListId = mData->mListId;
    }
  } else {
    if (mData->mActive) {
      scene.AddContextNodeToList(*this, mData->mListId);
      mListId = mData->mListId;
    } else {
      scene.RemoveContextNodeFromAllLists(*this);
      mListId = 0xffff;
    }
    mActive = mData->mActive;
  }
  x2d_ = mData->xb_;
}

void CContextSceneNode::PostPullTransferData(CScene&) {}
