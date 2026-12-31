#pragma once

#include "MetroidPrime/CScriptMsg.hpp"
#include "types.h"

class CCameraShakerData;
class CEntityGOC;
class CStateManager;

namespace NCameraShakerUtils {
// The one shake that something has going on. The names of the members are guesses.
class CCameraShakerTracker {
public:
  enum ETarget {
    kT_Camera = 0,
    kT_HUD = 1,
  };

  CCameraShakerTracker();
  ~CCameraShakerTracker();

  void StartCameraShake(CStateManager& mgr, const CEntityGOC& entity, CCameraShakerData& data,
                        const NScriptMsg::SOriginator& originator);
  void StopCameraShake(CStateManager& mgr, const CEntityGOC& entity);

private:
  void Remove(CStateManager& mgr);

  int mShakerId; // -1 when there is none
  ETarget mTarget;
  uint mAccumulator;
};
CHECK_SIZEOF(CCameraShakerTracker, 0xc);

NScriptMsg::SOriginator GetOriginatorFromAnimEventSource(CStateManager& mgr, TUniqueId id);
} // namespace NCameraShakerUtils
