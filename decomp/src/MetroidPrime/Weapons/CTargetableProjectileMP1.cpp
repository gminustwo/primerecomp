#include "MetroidPrime/Weapons/CTargetableProjectileMP1.hpp"

#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/optional_object.hpp"

CTargetableProjectileMP1::CTargetableProjectileMP1(
    const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
    CGameArea& area, EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 materials,
    const CDamageInfoMP1& damage, const CDamageInfoMP1& damage2, TUniqueId owner,
    const TToken< CWeaponDescription >& weapDesc, TUniqueId homingTarget, uint attribs,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
    CObjectId visorSfx, bool sendCollideMsg)
: CEnergyProjectileMP1(mgr, info, desc, area, type, xf, materials, damage, owner, homingTarget,
                       attribs | CWeaponMP1::kPA_BigProjectile | CWeaponMP1::kPA_PartialCharge |
                           CWeaponMP1::kPA_PlasmaProjectile,
                       false, CVector3f(1.f, 1.f, 1.f), visorParticle,
                       rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
                       visorSfx, sendCollideMsg, 1.f)
, mWeaponDesc(weapDesc)
, mDamage(damage2) {
  MaterialList().Add(kMT_Target);
  MaterialList().Add(kMT_Orbit);
}

void* CTargetableProjectileMP1::TypesMatch(int type) const {
  if (type == kTI_CTargetableProjectileMP1) {
    return const_cast< CTargetableProjectileMP1* >(this);
  }
  return CEnergyProjectileMP1::TypesMatch(type);
}

bool CTargetableProjectileMP1::Explode(const CVector3f& pos, const CVector3f& normal,
                                       EWeaponCollisionResponseTypes type, CStateManager& mgr,
                                       const CDamageVulnerabilityMP1& dVuln, TUniqueId hitActor) {
  const bool ret = CEnergyProjectileMP1::Explode(pos, normal, type, mgr, dVuln, hitActor);

  if (!GetWeaponActive()) {
    const TUniqueId projOwner = GetHitProjectileOwner();
    if (projOwner != kInvalidUniqueId &&
        projOwner == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
      const CActorMP1* act =
          TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(GetOwnerId()));
      if (act) {
        const CVector3f aimPosition = act->GetAimPosition(mgr, 0.f);
        const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
            true, mgr, mWeaponDesc, GetType(),
            CTransform4f::LookAt(mProjectile->GetTranslation(), aimPosition, CVector3f::skUpVector,
                                 1.9073486e-06f),
            kMT_Player, mDamage, projOwner, act->GetAreaId(), GetOwnerId(), 0, false,
            CVector3f(1.f, 1.f, 1.f), rstl::optional_object< TLockedToken< CGenDescription > >(),
            rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
            CObjectId::Invalid(), false, 1.f);
        CEnergyProjectileMP1* projectile =
            TCastToPtr< CEnergyProjectileMP1 >(GameLogicMP1(mgr).ObjectById(id));
        if (projectile) {
          projectile->AddMaterial(kMT_Orbit, mgr);
          GameLogicMP1(mgr).GetPlayer()->SetAimTargetId(id);
          GameLogicMP1(mgr).GetPlayer()->SetOrbitTargetId(id, mgr);
          SetHitProjectileOwner(kInvalidUniqueId);
          projectile->SetHitProjectileOwner(projOwner);
        }
      }
    }
  }

  return ret;
}

CVector3f CTargetableProjectileMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  static float tickRecip = 1.f / CProjectileWeapon::GetTickTime();
  CVector3f translation = GetTranslation();
  CVector3f velocity = tickRecip * GetProjectile().GetVelocity();
  CVector3f gravity = tickRecip * GetProjectile().GetGravity();

  return (dt * (dt * (gravity * 0.5f))) + (dt * velocity) + translation;
}

void CTargetableProjectileMP1::ResolveCollisionWithActor(const CRayCastResultMP1& res,
                                                         CActorMP1& act, CStateManager& mgr) {

  CVector3f aimPosition = GetAimPosition(mgr, 0.1f);
  CTransform4f xf =
      CTransform4f::LookAt(GetTranslation(), aimPosition, CVector3f::skUpVector, 1.9073486e-06f);
  xf.SetTranslation(GetTranslation());
  SetTransform(xf);
  CEnergyProjectileMP1::ResolveCollisionWithActor(res, act, mgr);
}

CTargetableProjectileMP1::~CTargetableProjectileMP1() {}
