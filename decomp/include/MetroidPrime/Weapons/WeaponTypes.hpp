#pragma once

#include "types.h"

// Same values as the GameCube game's.
enum EWeaponType : signed char {
  kWT_None = -1,
  kWT_Power,
  kWT_Ice,
  kWT_Wave,
  kWT_Plasma,
  kWT_Bomb,
  kWT_PowerBomb,
  kWT_Missile,
  kWT_BoostBall,
  kWT_Phazon,
  kWT_AI,
  kWT_PoisonWater,
  kWT_Lava,
  kWT_Heat,
  kWT_Unused1,
  kWT_OrangePhazon,
  kWT_Max
};

// What a projectile that hits something shows and sounds like. The GameCube game's, with one more:
// a door's.
enum EWeaponCollisionResponseTypes : int {
  kWCR_None,
  kWCR_Default,
  kWCR_Unknown2,
  kWCR_Metal,
  kWCR_Grass,
  kWCR_Ice,
  kWCR_Goo,
  kWCR_Wood,
  kWCR_Water,
  kWCR_Mud,
  kWCR_Lava,
  kWCR_Sand,
  kWCR_Projectile,
  kWCR_Door, // new; the name is a guess
  kWCR_OtherProjectile,
  kWCR_Unknown15,
  kWCR_Unknown16, // a CScriptActorMP1 that deflects
  kWCR_EnemyNormal,
  kWCR_EnemySpecial,
  kWCR_EnemyShielded,
  // Then each kind of enemy when hit, when hit in a special way and when shielded.
  kWCR_Unknown20 = 20,
  kWCR_FlyingPirate = 25,
  kWCR_Unknown29 = 29,
  kWCR_RipperNormal = 33,
  kWCR_Unknown34 = 34,
  kWCR_Unknown35 = 35,
  kWCR_Unknown37 = 37,
  kWCR_ChozoGhost = 39,
  kWCR_Unknown40 = 40,
  kWCR_Unknown42 = 42,
  kWCR_AtomicBeta = 43,
  kWCR_AtomicAlpha = 44,
  kWCR_Unknown50 = 50,
  kWCR_Unknown52 = 52,
  kWCR_Unknown66 = 66,
  kWCR_Unknown74 = 74,
  kWCR_Unknown82 = 82,
  kWCR_Unknown84 = 84,
  kWCR_Unknown93 = 93,
  kWCR_RipperShielded = 97,
  kWCR_Unknown99 = 99,
  kWCR_Unknown101 = 101,
  kWCR_Unknown104 = 104,
  kWCR_AtomicBetaReflect = 107,
  kWCR_AtomicAlphaReflect = 108,
  kWCR_Unknown114 = 114,
};

// Two bytes; the GameCube game's was eight.
class CWeaponModeMP1 {
public:
  inline CWeaponModeMP1(EWeaponType type = kWT_None, bool charged = false, bool comboed = false,
                        bool instantKill = false)
  : mType(type), mCharged(charged), mComboed(comboed), mInstantKill(instantKill), mUnused(0) {}

  inline EWeaponType GetType() const { return mType; }
  inline bool IsCharged() const { return mCharged; }
  inline bool IsComboed() const { return mComboed; }
  inline bool IsInstantKill() const { return mInstantKill; }

  static inline CWeaponModeMP1 Invalid() { return CWeaponModeMP1(kWT_None); }

private:
  EWeaponType mType;
  uchar mCharged : 1;
  uchar mComboed : 1;
  uchar mInstantKill : 1;
  uchar mUnused : 5; // the constructors clear the whole byte
};
CHECK_SIZEOF(CWeaponModeMP1, 2);
