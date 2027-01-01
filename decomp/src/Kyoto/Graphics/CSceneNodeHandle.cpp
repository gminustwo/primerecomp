#include "Kyoto/Graphics/CSceneNodeHandle.hpp"

CSceneNodeHandle::CSceneNodeHandle() : mType(ISceneNode::kT_Invalid), mIndex(uint(-1)) {}

void CSceneNodeHandle::Assign(ISceneNode::EType type, uint index) {
  mType = type;
  mIndex = index;
}

void CSceneNodeHandle::Clear() {
  mType = ISceneNode::kT_Invalid;
  mIndex = uint(-1);
}

ISceneNodeHandle::~ISceneNodeHandle() {}

