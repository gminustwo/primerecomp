#include "Kyoto/Graphics/CRenderSceneNode.hpp"

CRenderSceneNodeData::CRenderSceneNodeData()
: mTransform(CTransform4f::skIdentity), mListId(0), mActive(false), mGroupId(0) {}

CRenderSceneNodeData::~CRenderSceneNodeData() {}
