#include "MetroidPrime/Weapons/CElectricBeamProjectileMP1.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Weapons/CElectricBeamInfoMP1.hpp"
#include "rstl/string.hpp"

CElectricBeamProjectileMP1::CElectricBeamProjectileMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc, CGameArea& area,
    const CObjectId& areaAssetId, EWeaponType type, const CElectricBeamInfoMP1& beam, const CTransform4f& xf,
    EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner, uint attribs)
: CBeamProjectileMP1(mgr, info, desc, area, rstl::string_l("ElectricBeamProjectile"), type, xf,
                     int(beam.GetMaxLength()), beam.GetRadius(), beam.GetTravelSpeed(), excludeMaterial, damage, owner,
                     attribs, false)
, mGenDescription(NParticleUtilsMP1::build_gen_description(CObjectId(beam.GetParticleId()), areaAssetId))
, mElementGen(NParticleUtilsMP1::elementgen_build(
      area.GetSceneProxy(), mGenDescription,
      NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)))
, mFadeSpeed(beam.GetFadeSpeed())
, mIntensity(0.f)
, mDamageTimer(0.f)
, mDamageInterval(beam.GetDamageInterval())
, mFiring(false) {
  if (beam.GetElectric2().GetObjectTag() == CObjectTag::Invalid()) {
    mElectric.reset(static_cast< CParticleElectric* >(NParticleUtilsMP1::electric_build(
        area.GetSceneProxy(), TLockedToken< CElectricDescription >(beam.GetElectric()),
        NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData))));
  } else {
    mElectric2.reset(static_cast< CParticleElectric2* >(NParticleUtilsMP1::electric2_build(
        area.GetSceneProxy(), TLockedToken< CParticleElectric2Description >(beam.GetElectric2()),
        NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData), false)));
  }
  mElementGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  ParticleGenBase()->SetParticleEmission(false, CParticleGen::kR_Yes);
}

CParticleGen* CElectricBeamProjectileMP1::ParticleGenBase() {
  if (mElectric2.get() != nullptr) {
    return mElectric2.get();
  }
  return mElectric.get();
}

void CElectricBeamProjectileMP1::Touch(CActorMP1& actor, CStateManager& mgr) {}

void CElectricBeamProjectileMP1::UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (mDamageTimer <= 0.f) {
    CauseDamage(true);
  }
  if (GetDamageType() == kDT_Actor) {
    mDamageTimer = mDamageInterval;
    CauseDamage(false);
  }
  mDamageTimer -= dt;
  if (!close_enough(mFadeSpeed, 0.f)) {
    mIntensity = CMath::NeonMin(mIntensity + (mFiring ? 1.f : -1.f) / mFadeSpeed * dt, 1.f);
    if (mIntensity < 0.f) {
      ResetBeam(mgr, true);
      mIntensity = 0.f;
      return;
    }
  } else {
    mIntensity = 1.f;
  }
  CBeamProjectileMP1::UpdateFx(xf, dt, mgr);
  NParticleUtilsMP1::elementgen_set_modulation_color(*mElementGen,
                                                     CColor4i::FromColor4f(CColor4f(1.f, 1.f, 1.f, mIntensity)));
  const bool contact = GetDamageType() != kDT_None;
  if (contact) {
    NParticleUtilsMP1::elementgen_set_global_orientation(
        *mElementGen, CTransform4f::LookAt(CVector3f::skZeroVector, GetSurfaceNormal(), CVector3f::skUpVector,
                                           1.9073486e-06f));
    NParticleUtilsMP1::elementgen_set_global_translation(*mElementGen, GetCurrentPos() + 0.001f * GetSurfaceNormal());
  }
  mElementGen->SetParticleEmission(contact, CParticleGen::kR_Yes);
  mElementGen->Update(dt, NParticle::TUpdateFlags(1));
  if (mElectric2.get() != nullptr) {
    UpdateBolt(*mElectric2, dt);
  } else {
    UpdateBolt(*mElectric, dt);
  }
}

// The two kinds of bolt have the same functions, but not from one base.
template < typename T >
[[gnu::always_inline]] inline void CElectricBeamProjectileMP1::UpdateBolt(T& bolt, float dt) const {
  bolt.SetModulationColor(CColor4i::FromColor4f(CColor4f(1.f, 1.f, 1.f, mIntensity)), true);
  bolt.SetParticleEmission(true, CParticleGen::kR_Yes);
  CVector3f direction = GetCurrentPos() - GetBeamTransform().GetTranslation();
  if (direction.IsNormalizable()) {
    direction.Normalize();
  }
  bolt.SetStartLocation(GetBeamTransform().GetTranslation());
  bolt.SetStartVelocity(direction);
  bolt.SetEndLocation(GetCurrentPos());
  bolt.SetEndVelocity(-direction);
  bolt.Update(dt, NParticle::TUpdateFlags(1));
}

void CElectricBeamProjectileMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (GetActive()) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.AddParticleGen(*mElementGen, 0.f);
    logic.AddParticleGen(*GetParticleGenBase(), 0.f);
  }
}

const CParticleGen* CElectricBeamProjectileMP1::GetParticleGenBase() const {
  if (mElectric2.get() != nullptr) {
    return mElectric2.get();
  }
  return mElectric.get();
}

void CElectricBeamProjectileMP1::Fire(const CTransform4f& xf, CStateManager& mgr, bool xRayGhost) {
  mFiring = true;
  SetActive(true);
  mIntensity = 0.f;
}

void CElectricBeamProjectileMP1::SetActive(bool active) {
  CActorMP1::SetActive(active);
  ParticleGenBase()->EnableSystem(active);
}

void CElectricBeamProjectileMP1::ResetBeam(CStateManager& mgr, bool fullReset) {
  if (fullReset) {
    SetActive(false);
    mElementGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    ParticleGenBase()->SetParticleEmission(false, CParticleGen::kR_Yes);
    CBeamProjectileMP1::ResetBeam(mgr, true);
  } else {
    mFiring = false;
  }
}

void CElectricBeamProjectileMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (msg == kSM_Registered) {
    GameLogicMP1(mgr).AddWeaponId(GetOwnerId(), GetType());
    CauseDamage(true);
  }
  CGameProjectileMP1::AcceptScriptMsg(msg, sender, mgr);
}
