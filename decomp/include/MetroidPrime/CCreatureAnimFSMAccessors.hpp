#pragma once

#include "MetroidPrime/IActorAnimFSMAccessors.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "types.h"

// Those of an entity with a CAnimationMountRiderGOC: whoever rides on it.
class CCreatureAnimFSMAccessors : public IActorAnimFSMAccessors {
public:
  inline explicit CCreatureAnimFSMAccessors(TUniqueId mountRider) : mMountRider(mountRider) {} // a guess

  bool IsRider(const CStateManager& mgr) const override;
  void GetAnimCtrlRiderHierarchy(CStateManager& mgr, THierarchy& riders) const override;

private:
  TUniqueId mMountRider; // the name is a guess
};
CHECK_SIZEOF(CCreatureAnimFSMAccessors, 0x10);
