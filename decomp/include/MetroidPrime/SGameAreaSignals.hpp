#pragma once

#include "MetroidPrime/TGOCBaseSignal.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

// What an area's components listen to, named after CGameAreaManager's functions that send them.
struct SGameAreaSignals {
  TFrameSignal mBeginFrame;
  TFrameSignal mBeforeThink;
  TFrameSignal mThink;
  TFrameSignal mAfterThink;
  TFrameSignal mBeforePhysics;
  TFrameSignal mUpdatePhysics;
  TFrameSignal mAfterPhysics;
  TTouchVisitorSignal mSpecialCaseTouch;
  TStateSignal mBeforeTouch;
  TStateSignal mAfterTouch;
  TStateSignal mCinematicStarted;
  TFrameSignal mBeforeUpdateDisplayManager;
  TFrameSignal mAfterUpdateDisplayManager;
  TRenderFrameSignal mUpdateEffects;
  TRenderFunctorSignal mUpdateCharacterEffects;
  TStateSignal mBeforeUpdateRenderState;
  TRenderStateSignal mUpdateRenderState;
  TInventorySignal mInventory;
  TInventorySignal mInventoryCapacity;
  TVisibilitySignal mSceneVisibility;
};
CHECK_SIZEOF(SGameAreaSignals, 0x1400);
