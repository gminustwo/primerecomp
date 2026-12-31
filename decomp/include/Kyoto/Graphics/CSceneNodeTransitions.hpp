#pragma once

#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The nodes that have just been made active, for the scene: it looks only at those of the others that were already.
class CSceneNodeTransitions {
public:
  typedef rstl::vector< rstl::rc_ptr< ISceneNodeHandle > > THandles; // the name is a guess

  CSceneNodeTransitions();
  ~CSceneNodeTransitions();

  void AddActivationHandle(const rstl::rc_ptr< ISceneNodeHandle >& handle);
  const THandles& GetActivationHandles() const;
  void ClearActivationHandles();

private:
  THandles mActivationHandles;
};
CHECK_SIZEOF(CSceneNodeTransitions, 0x10);
