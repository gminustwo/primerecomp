#pragma once

#include "MetroidPrime/Typedefs/TriggerDetectionStates/ITriggerDetectionStates.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

struct SLdrTriggerDetectionStatesGroup;

// What an object has to do, and what it must not do. The names of the fields are guesses.
class CTriggerDetectionStatesGroup {
public:
  CTriggerDetectionStatesGroup(const SLdrTriggerDetectionStatesGroup& data);

  bool EntityPassesDetectionLogic(const CStateManager& mgr, const CEntityGOC& entity) const;

private:
  bool mUseWanted;
  bool mUseUnwanted;
  rstl::auto_ptr< ITriggerDetectionStates > mWanted;
  rstl::auto_ptr< ITriggerDetectionStates > mUnwanted;
};
CHECK_SIZEOF(CTriggerDetectionStatesGroup, 0x28);
