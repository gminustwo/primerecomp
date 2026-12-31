#pragma once
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "types.h"

class CTargetableProjectileMP1 : public CEnergyProjectileMP1 {
public:
  CTargetableProjectileMP1(
      const CStateManager& mgr, const CEntityInfoMP1& info,
      const TToken< CWeaponDescription >& desc, CGameArea& area, EWeaponType type,
      const CTransform4f& xf, EMaterialTypesMP1 materials, const CDamageInfoMP1& damage,
      const CDamageInfoMP1& damage2, TUniqueId owner, const TToken< CWeaponDescription >& weapDesc,
      TUniqueId homingTarget, uint attribs,
      const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
      CObjectId visorSfx, bool sendCollideMsg);
  ~CTargetableProjectileMP1() override;
  void* TypesMatch(int type) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  void ResolveCollisionWithActor(const CRayCastResultMP1& res, CActorMP1& act,
                                 CStateManager& mgr) override;
  bool Explode(const CVector3f& pos, const CVector3f& normal, EWeaponCollisionResponseTypes type,
               CStateManager& mgr, const CDamageVulnerabilityMP1& dVuln,
               TUniqueId hitActor) override;

private:
  TToken< CWeaponDescription > mWeaponDesc;
  CDamageInfoMP1 mDamage;

  friend struct STargetableProjectileMP1Layout;
};
CHECK_SIZEOF(CTargetableProjectileMP1, 0x580);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct STargetableProjectileMP1Layout {};
#pragma clang diagnostic pop
