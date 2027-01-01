#pragma once

#include "types.h"

// What the gun and Samus's arms do. The names of the values are the GameCube game's.
namespace SamusGun {
enum ELegacyAnimType {
  kGAT_BasePosition,
  kGAT_Shoot,
  kGAT_ChargeUp,
  kGAT_ChargeLoop,
  kGAT_ChargeShoot,
  kGAT_FromMissile,
  kGAT_ToMissile,
  kGAT_MissileShoot,
  kGAT_MissileReload,
  kGAT_FromBeam,
  kGAT_ToBeam
};
// The numbers are what the animation database calls the states; the names are the GameCube game's.
enum EAnimationState : int {
  kAS_Wander = int(0x8f9e945f),
  kAS_Idle = 0x2368aa15,
  kAS_FreeLook = int(0xd8cb1269),
  kAS_ComboFire = 0x7cef7a1,
  kAS_Struck = 0x4cdb184d,
  kAS_Shoot = 0xaa92e6,       // guess
  kAS_LegacyAnim = 0x160c7aa1 // guess: takes an ELegacyAnimType
};
enum EFidgetType { kFT_Invalid = -1, kFT_Minor, kFT_Major };
} // namespace SamusGun
