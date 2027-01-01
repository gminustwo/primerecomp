#include "MetroidPrime/Enemies/CPoisonProjectileMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDamageEffectMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"

void* CPoisonProjectileMP1::TypesMatch(int type) const {
  if (type == kTI_CPoisonProjectileMP1) {
    return const_cast< CPoisonProjectileMP1* >(this);
  }
  return CEnergyProjectileMP1::TypesMatch(type);
}

CPoisonProjectileMP1::CPoisonProjectileMP1(
    const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& weapon,
    CGameArea& area, EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
    const CDamageInfoMP1& damage, TUniqueId owner, const CPoisonInfoMP1& poison,
    TUniqueId homingTarget, uint flags, const CVector3f& scale,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
    CObjectId visorSfx, bool sendCollideMsg)
: CEnergyProjectileMP1(mgr, info, weapon, area, type, xf, excludeMaterial, damage, owner,
                       homingTarget, flags, false, scale, visorParticle,
                       rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
                       visorSfx, sendCollideMsg, 1.f)
, mPoisonInfo(poison) {}

CPoisonProjectileMP1::~CPoisonProjectileMP1() {}

bool CPoisonProjectileMP1::Explode(const CVector3f& pos, const CVector3f& normal,
                                   EWeaponCollisionResponseTypes type, CStateManager& mgr,
                                   const CDamageVulnerabilityMP1& vulnerability,
                                   TUniqueId hitActor) {
  const bool result =
      CEnergyProjectileMP1::Explode(pos, normal, type, mgr, vulnerability, hitActor);
  if (!mActive) {
    const CAABox box =
        CAABox(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f))
            .GetTransformedAABox(GetTransform() *
                                 CTransform4f::Scale(mPoisonInfo.GetDamageInfo().GetRadius()));
    CDamageEffectMP1GOC::CreateDamageEffectGameObject(
        mgr, mPoisonInfo.GetParticle(), mPoisonInfo.GetSpline(), GetUniqueId(),
        GetOwnerGOC()->EntityGOC()->GetAreaId(), GetTransform(), mPoisonInfo.GetDamageInfo(), box,
        1.f, CVector3f(1.f, 1.f, 1.f), mPoisonInfo.GetFlag3(), mPoisonInfo.GetX88(),
        mPoisonInfo.GetTexture(), mPoisonInfo.GetX8c(), mPoisonInfo.GetX90(),
        mPoisonInfo.GetFlag0(), mPoisonInfo.GetFlag1(), mPoisonInfo.GetFlag2());
  }
  return result;
}
