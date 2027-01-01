#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"

#include "Collision/CCollidableAABoxMP1.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"
#include "Reprimed.hpp"

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

void* CGameProjectileMP1::TypesMatch(int type) const {
  if (type == kTI_CGameProjectileMP1) {
    return const_cast< CGameProjectileMP1* >(this);
  }
  return CWeaponMP1::TypesMatch(type);
}

static CTransform4f clear_transform(const CTransform4f& xf) {
  CTransform4f result(xf);
  result.SetTranslation(CVector3f::skZeroVector);
  return result;
}

static CProjectileWeaponMP1*
new_projectile(const TToken< CWeaponDescription >& desc, CGameArea& area,
               const rstl::intrusive_ptr< CParticleExternalData >& data, const CTransform4f& xf,
               const CVector3f& scale, uint flags, float thermalHeat) {
  const uint seed = area.Random().Next();
  const CVector3f origin = xf.GetTranslation();
  const CTransform4f orientation = clear_transform(xf);
  return NEW CProjectileWeaponMP1(desc, area.GetSceneProxy(), data, seed, area.GetAssetId(),
                                  origin, orientation, CVector3f::skZeroVector, scale, flags,
                                  thermalHeat);
}

CGameProjectileMP1::CGameProjectileMP1(
    const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
    CGameArea& area, const rstl::string& name, EWeaponType type, const CTransform4f& xf,
    EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner,
    TUniqueId homingTarget, uint attribs, bool underwater, const CVector3f& scale,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
    const rstl::optional_object< TLockedToken< CParticleElectric2Description > >& visorElectric,
    CObjectId visorSfx, bool sendCollideMsg, float thermalHeat, bool hitsMorphBallShape)
: CWeaponMP1(mgr, info, owner, type, name, xf,
             CMaterialFilterMP1::MakeIncludeExclude(
                 CMaterialListMP1(kMT_Solid, kMT_NonSolidDamageable),
                 CMaterialListMP1(kMT_Projectile, kMT_ProjectilePassthrough, excludeMaterial)),
             CMaterialListMP1(kMT_Projectile), damage, attribs | GetBeamAttribType(type),
             CModelDataMP1())
, mVisorParticle(visorParticle)
, mVisorElectric(visorElectric)
, mVisorSfx(visorSfx)
, mProjectile(new_projectile(desc, area, mParticleData.mData, xf, scale,
                             (attribs & kPA_ParticleOPTS) != 0 ? 1 : 0, thermalHeat))
, mPreviousPos(xf.GetTranslation())
, mProjExtent(HasAttrib(kPA_BigProjectile) ? 0.25f : 0.1f)
, mHomingDt(0.03f)
, mTargetHomingTime(0.0)
, mCurHomingTime(mHomingDt)
, mHomingTargetId(homingTarget)
, mLastResolvedObj(kInvalidUniqueId)
, mHitProjectileOwner(kInvalidUniqueId)
, mPendingDamagee(kInvalidUniqueId)
, mWeaponDescId(desc.GetObjectTag().GetId())
, mMinHomingDist(0.f)
, mMinTimeForWater(0.f)
, mActive(true)
, mStartedUnderwater(underwater)
, mWaterUpdate(underwater)
, mInWater(underwater)
, mSendProjectileCollideMsg(sendCollideMsg)
, x3f8_5_(false)
, x3f8_6_(false)
, mHitsMorphBallShape(hitsMorphBallShape) {}

CWeaponMP1::EProjectileAttrib CGameProjectileMP1::GetBeamAttribType(EWeaponType type) {
  switch (type) {
  case kWT_Ice:
    return kPA_Ice;
  case kWT_Wave:
    return kPA_Wave;
  case kWT_Plasma:
    return kPA_Plasma;
  case kWT_Phazon:
    return kPA_Phazon;
  default:
    return kPA_None;
  }
}

void CGameProjectileMP1::Render(const CStateManager& mgr) const {
  mProjectile->Render();
  CWeaponMP1::Render(mgr);
}

CAABox CGameProjectileMP1::GetProjectileBounds() const {
  const CVector3f pos = GetTranslation();
  const CVector3f extent = CVector3f::skOneVector * mProjExtent;
  return CAABox(CVector3f::ByElementMin(mPreviousPos, pos) - extent,
                CVector3f::ByElementMax(mPreviousPos, pos) + extent);
}

rstl::optional_object< CAABox > CGameProjectileMP1::GetTouchBounds() const {
  if (!mActive) {
    return rstl::optional_object< CAABox >();
  }
  return GetProjectileBounds();
}

CProjectileTouchResult CGameProjectileMP1::CanCollideWithTrigger(CActorMP1& actor,
                                                                 CStateManager&) {
  const bool stops = TCastToPtr< CScriptWaterMP1 >(actor) != nullptr &&
                     mCurTime >= mMinTimeForWater && !mStartedUnderwater &&
                     !mProjectile->GetWeaponDescription()->GetEWTR();
  return CProjectileTouchResult(stops ? actor.GetUniqueId() : kInvalidUniqueId);
}

CProjectileTouchResult CGameProjectileMP1::CanCollideWithGameObject(CActorMP1& actor,
                                                                    CStateManager& mgr) {
  if (CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(actor)) {
    if (HasAttrib(kPA_PartialCharge) || projectile->HasAttrib(kPA_PartialCharge)) {
      return CProjectileTouchResult(actor.GetUniqueId());
    }
    return CProjectileTouchResult(kInvalidUniqueId);
  }
  if (!actor.GetMaterialList().HasMaterial(kMT_Solid) && actor.HealthInfo(mgr) == nullptr) {
    return CProjectileTouchResult(kInvalidUniqueId);
  }
  if (actor.GetUniqueId() == mOwnerId || actor.GetUniqueId() == mLastResolvedObj ||
      actor.GetMaterialList().SharesMaterials(mFilter.GetExcludeList())) {
    return CProjectileTouchResult(kInvalidUniqueId);
  }
  if (CPatternedMP1* patterned = TCastToPtr< CPatternedMP1 >(actor)) {
    if (!patterned->CanBeShot(mgr, mProjectileAttribs)) {
      return CProjectileTouchResult(kInvalidUniqueId);
    }
  }
  return CProjectileTouchResult(actor.GetUniqueId());
}

// What everything solid has, for the new collision.
enum { kSolidFilter = 0x10000 };

CProjectileTouchResult CGameProjectileMP1::CanCollideWithComplexCollision(CActorMP1& actor,
                                                                          CStateManager&) {
  CPhysicsActorMP1* useActor;
  if (CScriptPlatformMP1* platform = TCastToPtr< CScriptPlatformMP1 >(actor)) {
    if (!platform->HasComplexCollision()) {
      return CProjectileTouchResult(actor.GetUniqueId());
    }
    useActor = platform;
  } else if (TCastToPtr< CPuddleToadGammaMP1 >(actor) != nullptr) {
    useActor = static_cast< CPhysicsActorMP1* >(&actor);
  } else {
    CCollisionActorMP1* collisionActor = TCastToPtr< CCollisionActorMP1 >(actor);
    if (collisionActor == nullptr) {
      return CProjectileTouchResult(actor.GetUniqueId());
    }
    if (collisionActor->GetOwnerId() == mOwnerId) {
      return CProjectileTouchResult(kInvalidUniqueId);
    }
    useActor = collisionActor;
  }

  const CCollidableObject* shape = useActor->GetCollisionPrimitive().get();
  const CTransform4f xf = useActor->GetPrimitiveTransform();
  const CVector3f delta = GetTranslation() - mPreviousPos;
  if (!delta.IsNormalizable()) {
    return CProjectileTouchResult(kInvalidUniqueId);
  }
  const CVector3f dir = delta.AsNormalized();
  const float length = delta.Magnitude();
  float distance = 0.f;
  CUnitVector3f normal = static_cast< const CUnitVector3f& >(CVector3f::skUpVector);
  CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
  const CVector3f way = dir * length;
  const NCollisionRayCast::ERayResult result =
      shape->RayCast(xf, CFixedLengthRay(mPreviousPos, way + mPreviousPos),
                     CIncludeCollisionFilter(CCollisionFilterList(kSolidFilter)), NCollisionRayCast::kBT_Unknown1,
                     distance, normal, material);
  const CDamageVulnerabilityMP1* vulnerability = actor.GetDamageVulnerability();
  const EVulnerability effect = vulnerability->GetVulnerability(mCurDamageInfo.GetWeaponMode(),
                                                                CDamageVulnerabilityMP1::kRD_No);
  const EDeflectionType deflection =
      vulnerability->GetDeflectionType(mCurDamageInfo.GetWeaponMode());
  const bool deflects = effect == kVN_Deflect && deflection != kDT_None;
  if (result != NCollisionRayCast::kRR_Miss && (result != NCollisionRayCast::kRR_Inside || !deflects)) {
    const CVector3f point = mPreviousPos + dir * distance;
    const CPlane plane(normal, CVector3f::Dot(point, normal));
    return CProjectileTouchResult(
        actor.GetUniqueId(),
        CRayCastResultMP1(distance, point, plane,
                          NGamePhysicsUtilsMP1::TranslateCollisionMaterial(material)));
  }
  if (deflects) {
    return CProjectileTouchResult(kInvalidUniqueId);
  }
  if (shape->GetObjectType() == 1) {
    // A sphere: it may be inside.
    if (CCollisionActorMP1* collisionActor = TCastToPtr< CCollisionActorMP1 >(actor)) {
      const float radius = collisionActor->GetSphereRadius();
      if ((mPreviousPos - collisionActor->GetTranslation()).MagSquared() < radius * radius) {
        const CVector3f point = mPreviousPos - (dir * radius) * 1.125f;
        const CUnitVector3f back(-dir);
        const CPlane plane(back, CVector3f::Dot(point, back));
        return CProjectileTouchResult(
            actor.GetUniqueId(), CRayCastResultMP1(0.f, point, plane, actor.GetMaterialList()));
      }
    }
  } else {
    const CVector3f start = mPreviousPos - way;
    static const CCollisionFilterList solid(kSolidFilter);
    // Its destructor does nothing, which the game's compiler saw.
    [[clang::no_destroy]] static const CIncludeCollisionFilter filter(solid);
    if (shape->RayCast(xf, CFixedLengthRay(start, way * 2.f + start), filter,
                       NCollisionRayCast::kBT_Unknown1, distance, normal, material)) {
      const CVector3f point = start + dir * distance;
      const CPlane plane(normal, CVector3f::Dot(point, normal));
      return CProjectileTouchResult(
          actor.GetUniqueId(),
          CRayCastResultMP1(distance, point, plane,
                            NGamePhysicsUtilsMP1::TranslateCollisionMaterial(material)));
    }
  }
  return CProjectileTouchResult(kInvalidUniqueId);
}

CProjectileTouchResult CGameProjectileMP1::CanCollideWith(CActorMP1& actor, CStateManager& mgr) {
  if (actor.GetDamageVulnerability()->GetVulnerability(
          mCurDamageInfo.GetWeaponMode(), CDamageVulnerabilityMP1::kRD_No) == kVN_PassThrough) {
    return CProjectileTouchResult(kInvalidUniqueId);
  }
  if (TCastToPtr< CScriptTriggerMP1 >(actor) != nullptr) {
    return CanCollideWithTrigger(actor, mgr);
  }
  if (TCastToPtr< CScriptPlatformMP1 >(actor) != nullptr ||
      TCastToPtr< CCollisionActorMP1 >(actor) != nullptr ||
      TCastToPtr< CPuddleToadGammaMP1 >(actor) != nullptr) {
    return CanCollideWithComplexCollision(actor, mgr);
  }
  return CanCollideWithGameObject(actor, mgr);
}

CRayCastResultMP1 CGameProjectileMP1::RayCollisionCheckWithWorld(
    TUniqueId& idOut, const CVector3f& start, const CVector3f& end, float length,
    TEntityList& nearList, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mTouchResults.clear();
  idOut = kInvalidUniqueId;
  mPendingDamagee = kInvalidUniqueId;
  CRayCastResultMP1 result;
  const CVector3f delta = end - start;
  if (!delta.IsNormalizable()) {
    return result;
  }
  const CVector3f dir = delta.AsNormalized();
  float best = length;
  const CRayCastResultMP1 world =
      logic.RayStaticIntersection(start, dir, length, mCollisionFilter);
  if (world.IsValid()) {
    best = world.GetTime();
    result = world;
  }
  for (TEntityList::iterator it = nearList.begin(); it != nearList.end(); ++it) {
    CActorMP1* actor = static_cast< CActorMP1* >(logic.ObjectById(*it));
    if (actor == nullptr) {
      continue;
    }
    const CProjectileTouchResult touch = CanCollideWith(*actor, mgr);
    if (touch.GetActorId() == kInvalidUniqueId) {
      continue;
    }
    if (touch.HasRayCastResult()) {
      if (touch.GetRayCastResult().GetTime() < best) {
        actor->Touch(*this, mgr);
        best = touch.GetRayCastResult().GetTime();
        result = touch.GetRayCastResult();
        mPendingDamagee = idOut = touch.GetActorId();
      }
      continue;
    }
    rstl::optional_object< CAABox > bounds = actor->GetTouchBounds();
    const CGameProjectileMP1* projectile = nullptr;
    if (const CScriptDoorMP1* door = TCastToPtr< CScriptDoorMP1 >(actor)) {
      bounds = door->GetProjectileBounds();
    } else if ((projectile = TCastToPtr< CGameProjectileMP1 >(actor)) != nullptr) {
      bounds = projectile->GetProjectileBounds();
    }
    if (!bounds.valid()) {
      continue;
    }
    CRayCastResultMP1 ray;
    const CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(actor);
    if (player != nullptr && mHitsMorphBallShape &&
        player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
      const rstl::ncrc_ptr< CCollidableObject > shape = player->GetCollisionPrimitive();
      const CTransform4f xf = player->GetPrimitiveTransform();
      float distance = 0.f;
      CUnitVector3f normal = static_cast< const CUnitVector3f& >(CVector3f::skUpVector);
      CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
      if (shape->RayCast(xf, CFixedLengthRay(mPreviousPos, end),
                         CIncludeCollisionFilter(CCollisionFilterList(kSolidFilter)),
                         NCollisionRayCast::kBT_Unknown1, distance, normal, material)) {
        // The game multiplies by the way, not by its direction.
        const CVector3f point = delta * distance + mPreviousPos;
        ray = CRayCastResultMP1(distance, point,
                                CPlane(normal, CVector3f::Dot(point, normal)),
                                NGamePhysicsUtilsMP1::TranslateCollisionMaterial(material));
      }
    } else {
      ray = CCollidableAABoxMP1(*bounds, actor->GetMaterialList())
                .CastRay(start, dir, length, CMaterialFilterMP1::skPassEverything,
                         CTransform4f::skIdentity);
    }
    if (ray.IsValid()) {
      if (ray.GetTime() < best) {
        result = ray;
        best = ray.GetTime();
        mPendingDamagee = idOut = touch.GetActorId();
      }
    } else if (bounds->PointInside(start) ||
               (projectile != nullptr && GetProjectileBounds().DoBoundsOverlap(*bounds))) {
      const CUnitVector3f back(-dir);
      result = CRayCastResultMP1(0.f, start, CPlane(back, CVector3f::Dot(start, back)),
                                 actor->GetMaterialList());
      mPendingDamagee = idOut = actor->GetUniqueId();
      break;
    }
  }
  if (mInWater && idOut == kInvalidUniqueId) {
    mInWater = false;
  }
  return result;
}

void CGameProjectileMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                         CStateManager& mgr) {
  CWeaponMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Registered:
    if (!GetActive()) {
      mProjectile->SetParticleEmission(false);
    }
    mProjectile->InitialUpdate();
    if (!GetActive()) {
      mProjectile->SetParticleEmission(true);
    }
    break;
  case kSM_Deleted:
    mProjectile.reset();
    break;
  case kSM_AddSplashInhabitant:
    if (!mInWater) {
      mInWater = true;
      mWaterUpdate = true;
    }
    break;
  case kSM_UpdateSplashInhabitant:
    if (!mWaterUpdate) {
      mWaterUpdate = true;
    }
    break;
  case kSM_RemoveSplashInhabitant:
    if (mWaterUpdate) {
      mWaterUpdate = false;
      mInWater = false;
    }
    break;
  default:
    break;
  }
}

void CGameProjectileMP1::FluidFXThink(EFluidState state, CScriptWaterMP1& water,
                                      CStateManager& mgr) {
  if (mProjectile->GetWeaponDescription()->GetSWTR()) {
    CWeaponMP1::FluidFXThink(state, water, mgr);
  }
}

void CGameProjectileMP1::ApplyDamageToActors(CStateManager& mgr, const CDamageInfoMP1& damage) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f forward = GetTransform().GetColumn(2);
  if (mPendingDamagee != kInvalidUniqueId) {
    if (const CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(mPendingDamagee))) {
      logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), mOwnerId, damage, GetFilter(),
                        forward, rstl::optional_object< CVector3f >(), true);
      if (HasAttrib(kPA_PlayerUnFreeze) &&
          actor->GetUniqueId() == logic.GetPlayer()->GetUniqueId() &&
          logic.GetPlayer()->GetFrozenState()) {
        logic.GetPlayer()->BreakFrozenState(mgr);
      }
    }
    mPendingDamagee = kInvalidUniqueId;
  }
  for (rstl::vector< CProjectileTouchResult >::iterator it = mTouchResults.begin();
       it != mTouchResults.end(); ++it) {
    if (const CActorMP1* actor = TCastToPtr< CActorMP1 >(
            const_cast< CEntityMP1* >(logic.GetObjectById(it->GetActorId())))) {
      logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), mOwnerId, damage, GetFilter(),
                        forward, rstl::optional_object< CVector3f >(), true);
      if (HasAttrib(kPA_PlayerUnFreeze) &&
          actor->GetUniqueId() == logic.GetPlayer()->GetUniqueId() &&
          logic.GetPlayer()->GetFrozenState()) {
        logic.GetPlayer()->BreakFrozenState(mgr);
      }
    }
  }
  mTouchResults.clear();
}

CRayCastResultMP1 CGameProjectileMP1::DoCollisionCheck(TUniqueId& idOut, CStateManager& mgr) {
  CRayCastResultMP1 result;
  if (mActive) {
    const CVector3f delta = GetTranslation() - mPreviousPos;
    TEntityList nearList;
    GameLogicMP1(mgr).BuildNearList(
        nearList, GetProjectileBounds(),
        CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_ProjectilePassthrough)), this);
    result = RayCollisionCheckWithWorld(idOut, mPreviousPos, GetTranslation(), delta.Magnitude(),
                                        nearList, mgr);
  }
  return result;
}

void CGameProjectileMP1::UpdateProjectileMovement(float dt, CStateManager& mgr) {
#ifdef REPRIMED
  // In water 0.625 of the way: the game wrote it as dt * dt, right for its steps of 1/60 s only.
  const float useDt = mWaterUpdate ? dt * (1.f / 60.f) * 37.5f : dt;
#else
  const float useDt = mWaterUpdate ? dt * dt * 37.5f : dt;
#endif
  mPreviousPos = GetTranslation();
  mProjectile->Update(useDt);
  SetTransform(mProjectile->GetTransformNoTranslation());
  SetTranslation(mProjectile->GetTranslation());
  UpdateHoming(dt, mgr);
}

void CGameProjectileMP1::UpdateHoming(float dt, CStateManager& mgr) {
  if (mActive && mHomingTargetId != kInvalidUniqueId && mHomingDt > 0.f) {
    mTargetHomingTime += dt;
    while (mTargetHomingTime >= mCurHomingTime) {
      Chase(mHomingDt, mgr);
      mCurHomingTime += mHomingDt;
    }
  }
}

void CGameProjectileMP1::Chase(float dt, CStateManager& mgr) {
  if (!mProjectile->IsProjectileActive() || mHomingTargetId == kInvalidUniqueId) {
    return;
  }
  const CActorMP1* actor = TCastToPtr< CActorMP1 >(
      const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(mHomingTargetId)));
  if (actor == nullptr) {
    return;
  }
  if (!actor->GetMaterialList().HasMaterial(kMT_Target) &&
      !actor->GetMaterialList().HasMaterial(kMT_Player)) {
    mHomingTargetId = kInvalidUniqueId;
    return;
  }
  CVector3f homingPos = actor->GetHomingPosition(mgr, 0.f);
  const CWallCrawlerSwarmMP1* swarm =
      TCastToPtr< CWallCrawlerSwarmMP1 >(const_cast< CActorMP1* >(actor));
  if (swarm != nullptr) {
    const int id = swarm->GetCurrentLockOnId();
    if (!swarm->GetLockOnLocationValid(id)) {
      mHomingTargetId = kInvalidUniqueId;
      return;
    }
    homingPos = swarm->GetLockOnLocation(id);
  }
  CVector3f delta = homingPos - mProjectile->GetTranslation();
  const float distance = delta.Magnitude();
  if (mMinHomingDist > 0.f && distance < mMinHomingDist) {
    mHomingTargetId = kInvalidUniqueId;
    return;
  }
  // It gets there with the next few steps anyway.
  if (distance <= mProjectile->GetVelocity().Magnitude() * 0.5f * dt) {
    return;
  }
  const CPhysicsActorMP1* physicsActor =
      TCastToPtr< CPhysicsActorMP1 >(const_cast< CActorMP1* >(actor));
  if (swarm == nullptr && physicsActor == nullptr) {
    const rstl::optional_object< CAABox > bounds = actor->GetTouchBounds();
    if (bounds.valid()) {
      delta.SetY(delta.GetY() +
                 (bounds->GetMaxPoint().GetY() - bounds->GetMinPoint().GetY()) * 0.5f);
    }
  }
  CQuaternion rotation = CQuaternion::ShortestRotationArc(
      mProjectile->GetTransformNoTranslation().GetColumn(2), delta);
  const float cosine = rotation.GetScalar() * (rotation.GetScalar() * 2.f) - 1.f;
  if (cosine > 0.99f) {
    return;
  }
  const float turnRate =
      mWaterUpdate ? mProjectile->GetMaxTurnRate() * 0.5f : mProjectile->GetMaxTurnRate();
  const CRelAngle maxTurn = CRelAngle::FromDegrees(turnRate * dt);
  const CRelAngle turn = CRelAngle::FromRadians(float(acos(cosine)));
  if (maxTurn.AsRadians() < turn.AsRadians()) {
    const float half = maxTurn.AsRadians() * 0.5f;
    const float scale = sinf(half) / sinf(turn.AsRadians() * 0.5f);
    rotation = CQuaternion(cosf(half), rotation.GetVector() * scale);
  }
  CTransform4f xf = rotation.BuildTransform4f() * mProjectile->GetTransformNoTranslation();
  xf.Orthonormalize();
  mProjectile->SetWorldSpaceOrientation(xf);
}

void CGameProjectileMP1::ResolveCollisionWithActor(const CRayCastResultMP1&, CActorMP1& actor,
                                                   CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f backward = -CVector3f(GetTransform().GetColumn(2)).AsNormalized();
  if (TCastToPtr< CPlayerMP1 >(actor) == nullptr) {
    return;
  }
  const bool electric = mVisorElectric.valid();
  const bool particle = !electric && mVisorParticle.valid();
  if (!electric && !particle) {
    return;
  }
  if (logic.GetPlayer()->GetCameraState() != CPlayerMP1::kCS_FirstPerson) {
    return;
  }
  const CVector3f view =
      logic.GetCameraManager()->GetCurrentCameraTransform(mgr).GetColumn(2).AsNormalized();
  const float angle =
      CMath::FastArcCosR(CVector3f::Dot(backward, view)) * (0.5f / CMath::skPi) * 360.f;
  if (!(angle <= 45.f)) {
    return;
  }
  const bool managed = !electric && x3f8_6_;
  if (managed &&
      logic.GetVisorEffectManager()->HasActiveManagedEffect(
          CVisorEffectManagerMP1::kME_Projectile)) {
    logic.GetVisorEffectManager()->AddEffectParticle(CVisorEffectManagerMP1::kME_Projectile, mgr);
  } else {
    const TUniqueId id = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
        mgr,
        particle ? rstl::optional_object< TToken< CGenDescription > >(*mVisorParticle)
                 : rstl::optional_object< TToken< CGenDescription > >(),
        rstl::optional_object< TToken< CElectricDescription > >(),
        electric ? rstl::optional_object< TToken< CParticleElectric2Description > >(*mVisorElectric)
                 : rstl::optional_object< TToken< CParticleElectric2Description > >(),
        skWhite, CHUDBillboardEffectMP1::kST_Unknown1);
    if (managed) {
      logic.GetVisorEffectManager()->SetManagedEffect(CVisorEffectManagerMP1::kME_Projectile, id,
                                                      mgr);
      logic.GetVisorEffectManager()->AddEffectParticle(CVisorEffectManagerMP1::kME_Projectile,
                                                       mgr);
    }
  }
  NMP1AudioUtils::CSfxManager::SfxStart(mVisorSfx, *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f, false,
                                        0);
  if (mSendProjectileCollideMsg) {
    logic.DeliverScriptMsg(logic.GetPlayer(), GetUniqueId(), kSM_ProjectileCollide);
  }
}
