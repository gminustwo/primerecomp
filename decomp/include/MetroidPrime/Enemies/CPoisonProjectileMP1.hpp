#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/Enemies/CPoisonInfoMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "types.h"

// A projectile that leaves a poisonous cloud where it hits.
class CPoisonProjectileMP1 : public CEnergyProjectileMP1 {
public:
  CPoisonProjectileMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                       const TToken< CWeaponDescription >& weapon, CGameArea& area,
                       EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                       const CDamageInfoMP1& damage, TUniqueId owner, const CPoisonInfoMP1& poison,
                       TUniqueId homingTarget, uint flags, const CVector3f& scale,
                       const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
                       CObjectId visorSfx, bool sendCollideMsg);
  ~CPoisonProjectileMP1() override;

  void* TypesMatch(int type) const override;
  bool Explode(const CVector3f& pos, const CVector3f& normal, EWeaponCollisionResponseTypes type,
               CStateManager& mgr, const CDamageVulnerabilityMP1& vulnerability,
               TUniqueId hitActor) override;

private:
  CPoisonInfoMP1 mPoisonInfo;

  friend struct SPoisonProjectileMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPoisonProjectileMP1Layout {
  CHECK_OFFSETOF(CPoisonProjectileMP1, mPoisonInfo, 0x530);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CPoisonProjectileMP1, 0x600);
