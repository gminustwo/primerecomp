#include "MetroidPrime/Weapons/CBombMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

static const float kBombBoxAllowance = 0.2f;

static const CIncludeExcludeCollisionFilterMP1 skSolidFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_Character, kMT_Player, kMT_ProjectilePassthrough)));

CBombMP1::CBombMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                   TToken< CGenDescription > particle1, TToken< CGenDescription > particle2,
                   TToken< CGenDescription > particle3, TUniqueId owner, float fuseTime,
                   const CTransform4f& xf, const CDamageInfoMP1& damage, uint attribs,
                   const rstl::ncrc_ptr< CGameArea >& area)
: CWeaponMP1(mgr, info, owner, kWT_Bomb, rstl::string_l("Bomb"), xf,
             CMaterialFilterMP1::MakeIncludeExclude(
                 CMaterialListMP1(kMT_Solid, kMT_Trigger, kMT_NonSolidDamageable),
                 CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Projectile, kMT_Bomb)),
             CMaterialListMP1(kMT_Projectile, kMT_Bomb), damage, attribs, CModelDataMP1())
, mVelocity(0.f, 0.f, 0.f)
, mAcceleration(0.f, 0.f, 0.f)
, mPrevLocation(xf.GetTranslation())
, mFuseTime(fuseTime)
, mParticle1(NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(particle1), area->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *area, &info, mParticleData.mData)))
, mParticle2(NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(particle2), area->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *area, &info, mParticleData.mData)))
, mParticle3(NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(particle3), area->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *area, &info, mParticleData.mData)))
, mParticle2Id(CToken(particle2).GetObjectTag().GetId())
, mIsNotDetonated(true)
, mBeingDragged(false)
, mDisableFuse(false)
, mFuseWasDisabled(false) {
  if (mParticle1.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle1, xf.GetTranslation());
  }
  if (mParticle2.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle2, xf.GetTranslation());
  }
  if (mParticle3.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle3, xf.GetTranslation());
  }
}

CBombMP1::~CBombMP1() {}

void CBombMP1::Explode(const CVector3f& pos, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  gameLogic.ApplyDamageToWorld(mgr, GetOwnerId(), *this, pos, GetCurrentDamageInfo(), GetFilter());
  NMP1AudioUtils::CSfxManager::AddEmitter(NMP1AudioSounds::SFXsam_misl_expl_01, *GetOwnerGOC(),
                                          GetTransform(), CVector3f::skZeroVector, true, false,
                                          0x7f, 0);
  gameLogic.InformListeners(pos, kLNT_BombExplode);
  gameLogic.RemoveWeaponId(GetOwnerId(), GetType());
  mIsNotDetonated = false;
  if (mParticle3.get() != nullptr) {
    mParticle3->ShutdownEffect();
  }
}

void CBombMP1::Touch(CActorMP1& actor, CStateManager& mgr) {}

void CBombMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const CVector3f origin = GetTranslation();
  const float radius = 0.9f * gameLogic.GetPlayer()->GetMorphBall()->GetBallRadius();
  const CAABox box(origin - CVector3f(radius, radius, radius),
                   origin + CVector3f(radius, radius, radius));
  const CVector3f forward =
      gameLogic.GetCameraManager()->GetCurrentCameraTransform(mgr).GetColumn(2);
  const CVector3f closestPoint = box.ClosestPointAlongVector(forward);
  if (mParticle1.get() != nullptr) {
    gameLogic.AddParticleGenExplicit(*mParticle1, closestPoint, box, 0.f);
  }
  if (mParticle2.get() != nullptr) {
    gameLogic.AddParticleGenExplicit(*mParticle2, closestPoint, box, 0.f);
  }
  if (mParticle3.get() != nullptr) {
    gameLogic.AddParticleGenExplicit(*mParticle3, closestPoint, box, 0.f);
  }
}

void CBombMP1::Render(const CStateManager& mgr) const {}

void CBombMP1::Think(float dt, CStateManager& mgr) {
  CWeaponMP1::Think(dt, mgr);
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (mParticle1.get() != nullptr) {
    mParticle1->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mDisableFuse || mFuseWasDisabled) {
    mFuseWasDisabled = true;
    if (mParticle3.get() != nullptr) {
      mParticle3->Update(dt, NParticle::TUpdateFlags(1));
    }
  }

  if (mIsNotDetonated) {
    if (mFuseTime <= 0.f) {
      Explode(GetTranslation(), mgr);
    }
    if (mFuseTime <= 0.5f) {
      UpdateExplosionFx(dt, mgr);
    }
    if (!mDisableFuse) {
      mFuseTime -= dt;
    }
  } else {
    UpdateExplosionFx(dt, mgr);
    if (mParticle2->IsSystemDeletable()) {
      gameLogic.DeleteObjectRequest(GetUniqueId());
    }
  }

  if (mIsNotDetonated) {
    if (mAcceleration.MagSquared() > 0.f) {
      mVelocity += dt * mAcceleration;
    }
    if (mVelocity.MagSquared() > 0.f) {
      mPrevLocation = GetTranslation();
      SetTranslation(dt * mVelocity + GetTranslation());
      const CVector3f diff = GetTranslation() - mPrevLocation;
      const float distance = diff.Magnitude();
      if (distance == 0.f) {
        Explode(GetTranslation(), mgr);
      } else {
        const CRayCastResultMP1 result = gameLogic.RayStaticIntersection(
            mPrevLocation, (1.f / distance) * diff, distance, skSolidFilter);
        if (result.IsValid()) {
          Explode(GetTranslation(), mgr);
        }
      }
    }
  }

  if (mParticle1.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle1, GetTranslation());
  }
  if (mParticle2.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle2, GetTranslation());
  }
  if (mParticle3.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle3, GetTranslation());
  }
  RS14_UpdateAudioHandle(mgr, dt);
}

void CBombMP1::UpdateExplosionFx(float dt, CStateManager& mgr) {
  if (!mIsNotDetonated || !mDisableFuse) {
    mParticle2->Update(dt, NParticle::TUpdateFlags(1));
  }
}

void CBombMP1::RS14_UpdateAudioHandle(CStateManager& mgr, float dt) {
  if (mPlaceSfx.IsValid() && mPlaceSfx.IsPlaying()) {
    const CTransform4f& before = mPlaceSfx.GetTransform();
    const CTransform4f& xf = GetTransform();
    mPlaceSfx.SetTransformAndFrameDelta(xf, xf.GetTranslation() - before.GetTranslation(), dt);
  }
}

void* CBombMP1::TypesMatch(int type) const {
  if (type == kTI_CBombMP1) {
    return const_cast< CBombMP1* >(this);
  }
  return CWeaponMP1::TypesMatch(type);
}

void CBombMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered:
    gameLogic.AddWeaponId(GetOwnerId(), GetType());
    mPlaceSfx = NMP1AudioUtils::CSfxManager::AddEmitter(
        NMP1AudioSounds::SFXsam_a_bombset_00_oneshot, *GetOwnerGOC(), GetTransform(),
        CVector3f::skZeroVector, true, false, 0x7f, 0);
    gameLogic.InformListeners(GetTranslation(), kLNT_BombExplode);
    break;
  case kSM_Deleted:
    if (mIsNotDetonated) {
      gameLogic.RemoveWeaponId(GetOwnerId(), GetType());
    }
    break;
  default:
    break;
  }
  CWeaponMP1::AcceptScriptMsg(msg, sender, mgr);
}

rstl::optional_object< CAABox > CBombMP1::GetTouchBounds() const {
  const float radius = mIsNotDetonated ? kBombBoxAllowance : GetCurrentDamageInfo().GetRadius();
  const CVector3f pos = GetTranslation();
  return CAABox(CVector3f(rstl::min_val(pos.GetX(), mPrevLocation.GetX()) - radius,
                          rstl::min_val(pos.GetY(), mPrevLocation.GetY()) - radius,
                          rstl::min_val(pos.GetZ(), mPrevLocation.GetZ()) - radius),
                CVector3f(rstl::max_val(pos.GetX(), mPrevLocation.GetX()) + radius,
                          rstl::max_val(pos.GetY(), mPrevLocation.GetY()) + radius,
                          rstl::max_val(pos.GetZ(), mPrevLocation.GetZ()) + radius));
}
