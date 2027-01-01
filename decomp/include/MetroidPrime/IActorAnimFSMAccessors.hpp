#pragma once

#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAnimationController;
class CStateManager;

// Whom an actor's animations move with. The names of the functions are those of CCreatureAnimFSMAccessors.
class IActorAnimFSMAccessors {
public:
  typedef rstl::reserved_vector< CAnimationController*, 6 > THierarchy;

  virtual ~IActorAnimFSMAccessors() {}
  virtual bool IsRider(const CStateManager& mgr) const = 0;
  virtual void GetAnimCtrlRiderHierarchy(CStateManager& mgr, THierarchy& riders) const = 0;
};
