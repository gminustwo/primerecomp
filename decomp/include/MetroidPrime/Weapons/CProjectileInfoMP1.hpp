#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "types.h"

class CInputStream;
class CPlayerMP1;
class CStateManager;
class CVector3f;
class CWeaponDescription;

// What an enemy shoots.
class CProjectileInfoMP1 {
public:
  CProjectileInfoMP1(const CObjectId& desc, const CObjectId& owner, const CDamageInfoMP1& damage);
  CProjectileInfoMP1(CInputStream& in, const CObjectId& owner);

  float GetInitialSpeed();
  // Where to aim to hit the player.
  CVector3f PredictInterceptPos(const CStateManager& mgr, const CVector3f& gunPos,
                                const CVector3f& aimPos, const CPlayerMP1& player, bool gravity,
                                float dt);
  static CVector3f PredictInterceptPos(const CStateManager& mgr, float speed,
                                       const CVector3f& gunPos, const CVector3f& aimPos,
                                       const CPlayerMP1& player, bool gravity, float dt);

  // The names are the GameCube game's.
  inline TCachedToken< CWeaponDescription >& Token() { return mWeaponDescription; }
  inline const CDamageInfoMP1& GetDamage() const { return mDamageInfo; }
  inline void SetDamage(const CDamageInfoMP1& damage) { mDamageInfo = damage; }

private:
  TCachedToken< CWeaponDescription > mWeaponDescription;
  CDamageInfoMP1 mDamageInfo;
};
CHECK_SIZEOF(CProjectileInfoMP1, 0x48);
