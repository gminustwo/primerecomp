#include "Kyoto/Graphics/CSceneNodeTransitions.hpp"

#include "rstl/reserve_by_doubling.hpp"

CSceneNodeTransitions::CSceneNodeTransitions() {}

CSceneNodeTransitions::~CSceneNodeTransitions() {}

void CSceneNodeTransitions::AddActivationHandle(const rstl::rc_ptr< ISceneNodeHandle >& handle) {
  rstl::reserve_by_doubling(mActivationHandles, ulong(long(mActivationHandles.size()) + 1), 1);
  mActivationHandles.push_back(handle);
}

const CSceneNodeTransitions::THandles& CSceneNodeTransitions::GetActivationHandles() const {
  return mActivationHandles;
}

void CSceneNodeTransitions::ClearActivationHandles() { mActivationHandles.clear(); }
