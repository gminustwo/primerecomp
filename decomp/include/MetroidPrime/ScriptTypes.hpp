#pragma once

#include "types.h"

// What the GameCube game's objects send each other. Its names; the ones marked are checked
// against Remastered's code, which has more after them.
enum EScriptObjectMessage : short {
  kSM_None = -1, // checked
  kSM_UNKM0 = 0,
  kSM_Activate = 1, // checked
  kSM_Arrived = 2,
  kSM_Close = 3,
  kSM_Deactivate = 4, // checked
  kSM_Decrement = 5,
  kSM_Follow = 6,
  kSM_Increment = 7,
  kSM_Next = 8,
  kSM_Open = 9,
  kSM_Reset = 10,
  kSM_ResetAndStart = 11,
  kSM_SetToMax = 12,
  kSM_SetToZero = 13,
  kSM_Start = 14,
  kSM_Stop = 15,
  kSM_StopAndReset = 16,
  kSM_ToggleActive = 17, // checked
  kSM_UNKM18 = 18,
  kSM_Action = 19,
  kSM_Play = 20,
  kSM_Alert = 21,
  kSM_InternalMessage00 = 22,
  kSM_OnFloor = 23,
  kSM_InternalMessage02 = 24,
  kSM_InternalMessage03 = 25,
  kSM_Falling = 26,
  kSM_OnIceSurface = 27,
  kSM_OnMudSlowSurface = 28,
  kSM_OnNormalSurface = 29,
  kSM_Touched = 30,
  kSM_AddPlatformRider = 31,
  kSM_LandOnNotFloor = 32,
  kSM_Registered = 33, // checked: when the entity has loaded
  kSM_Deleted = 34,
  kSM_InitializedInArea = 35, // checked: when all of the area's entities have
  kSM_WorldInitialized = 36,
  kSM_AddSplashInhabitant = 37,
  kSM_UpdateSplashInhabitant = 38,
  kSM_RemoveSplashInhabitant = 39,
  kSM_Jumped = 40,
  kSM_Damage = 41,
  kSM_InvulnDamage = 42,
  kSM_ProjectileCollide = 43,
  kSM_InSnakeWeed = 44,
  kSM_AddPhazonPoolInhabitant = 45,
  kSM_UpdatePhazonPoolInhabitant = 46,
  kSM_RemovePhazonPoolInhabitant = 47,
  kSM_SuspendedMove = 48,
  kSM_Unknown49 = 49, // from a projectile that bounces off
};

enum EScriptObjectState : int {
  kSS_Any = -1,
  kSS_Active = 0, // checked
  kSS_Arrived = 1,
  kSS_Closed = 2,
  kSS_Entered = 3,
  kSS_Exited = 4,
  kSS_Inactive = 5, // checked
  kSS_Inside = 6,
  kSS_MaxReached = 7,
  kSS_Open = 8,
  kSS_Zero = 9,
  kSS_Attack = 10,
  kSS_CloseIn = 11,
  kSS_Retreat = 12,
  kSS_Patrol = 13,
  kSS_Dead = 14,
  kSS_CameraPath = 15,
  kSS_CameraTarget = 16,
  kSS_DeactivateState = 17,
  kSS_Play = 18,
  kSS_MassiveDeath = 19,
  kSS_DeathRattle = 20,
  kSS_AboutToMassivelyDie = 21,
  kSS_Damage = 22,
  kSS_InvulnDamage = 23,
  kSS_MassiveFrozenDeath = 24,
  kSS_Modify = 25,
  kSS_ScanStart = 26,
  kSS_ScanProcessing = 27,
  kSS_ScanDone = 28,
  kSS_UnFrozen = 29,
  kSS_Default = 30,
  kSS_ReflectedDamage = 31,
  kSS_InheritBounds = 32,
};

// Remastered's own script engine: events and actions are four characters each ('ACTV'...).
namespace NScriptMsg {
struct EScriptEvent {
  uint mValue;
  friend inline bool operator==(EScriptEvent a, EScriptEvent b) { return a.mValue == b.mValue; }
};
struct EScriptAction {
  uint mValue;
  friend inline bool operator==(EScriptAction a, EScriptAction b) { return a.mValue == b.mValue; }
};

// The names are guesses.
static const EScriptEvent skNoEvent = {0};
static const EScriptAction skNoAction = {0};
} // namespace NScriptMsg

// SConnection and what belongs to it, which need the above.
#include "MetroidPrime/SConnection.hpp"
