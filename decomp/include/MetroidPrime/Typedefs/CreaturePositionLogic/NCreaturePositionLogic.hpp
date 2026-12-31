#pragma once

#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "types.h"

// What the logics share. The names are guesses, but for the space's.
namespace NCreaturePositionLogic {
enum EPositionStatus {
  kPS_None,
  kPS_NoLineOfSight,
  kPS_Unknown2,
  kPS_Away,
  kPS_AtWaypoint,
  kPS_AtPosition,
  kPS_Unknown6,
};

// The game inlines it.
inline void SetInitialLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) {
  if (behavior.SupportsDirectionalLocomotion()) {
    behavior.SetLocomotionMode(mgr, CPathFindNavigation::kLM_Directional);
  } else if (behavior.SupportsForwardLocomotion(mgr)) {
    behavior.SetLocomotionMode(mgr, CPathFindNavigation::kLM_Forward);
  }
}
} // namespace NCreaturePositionLogic
