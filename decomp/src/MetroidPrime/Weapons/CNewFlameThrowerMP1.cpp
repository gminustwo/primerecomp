#include "MetroidPrime/Weapons/CNewFlameThrowerMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CPuddleSporeMP1.hpp"
#include "MetroidPrime/Enemies/CPuddleToadGammaMP1.hpp"
#include "MetroidPrime/Enemies/CSnakeWeedSwarmMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CTargetableProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "Reprimed.hpp"

static const CDataEnumValue skRumble(NCOMPILE_TIME_CRC32::crc32guid("94f7ac9e-cb34-4ee1-9227-330063d5c4d0"));
static const CMaterialFilterMP1 skDamageFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_Character), CMaterialListMP1(kMT_ProjectilePassthrough));
static const CIncludeExcludeCollisionFilterMP1 skWorldFilter(skDamageFilter);
static const CIncludeExcludeCollisionFilterMP1
    skObjectFilter(CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_ProjectilePassthrough)));

// Into the ring of the swoosh's nodes.
static inline int WrapIndex(int index, int count) {
  const int wrapped = index % count;
  return wrapped < 0 ? wrapped + count : wrapped;
}

static inline int GetCurrentIndex(CParticleSwoosh& swoosh) {
  const TParticlePooledBuffer< SSwooshData >& nodes = NParticleUtilsMP1::swoosh_swoosh_list(swoosh);
  return WrapIndex(NParticleUtilsMP1::swoosh_get_current_emitter_index(swoosh), nodes.size());
}

CNewFlameThrowerMP1::CNewFlameThrowerMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                                         const TToken< CWeaponDescription >& desc, CGameArea& area,
                                         const CObjectId& areaId, const rstl::string& name, EWeaponType type,
                                         const CWeaponAssetInfoMP1& assetInfo, const CTransform4f& xf,
                                         EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage,
                                         TUniqueId owner, uint attribs)
: CGameProjectileMP1(mgr, info, desc, area, name, type, xf, excludeMaterial, damage, owner, kInvalidUniqueId, attribs,
                     false, CVector3f(1.f, 1.f, 1.f), rstl::optional_object< TLockedToken< CGenDescription > >(),
                     rstl::optional_object< TLockedToken< CParticleElectric2Description > >(), CObjectId::Invalid(),
                     false, 1.f, false)
, mRandom(99)
, mParticlesDoneTimer(0.f)
, mFlamesDoneTimer(0.f)
, mMainFireDesc(NParticleUtilsMP1::build_gen_description(assetInfo.mData[0], areaId))
, mMainSmokeDesc(NParticleUtilsMP1::build_gen_description(assetInfo.mData[4], areaId))
, mSwooshCenterDesc(NParticleUtilsMP1::build_swoosh_description(assetInfo.mData[2], areaId))
, mSwooshFireDesc(NParticleUtilsMP1::build_swoosh_description(assetInfo.mData[3], areaId))
, mFlameState(kFS_Default)
, mCurrentLitArea(kInvalidAreaUniqueId)
, mRenderAuxEffects(false)
, mSmokeStarted(false)
, mFiring(false)
, mRunningSlowish(false)
, mNewPointAdded(true)
, mActiveLighting(false)
, mFlameContactPoints(3, rstl::vector< SSortedListEntry >())
, mNumSmokeParticlesSpawned(0) {
  if (const CObjectTag* tag = gpResourceFactory->GetResourceIdByName("NFTLight")) {
    mLightDesc = NParticleUtilsMP1::build_gen_description(tag->GetId(), areaId);
  }
  if (const CObjectTag* tag = gpResourceFactory->GetResourceIdByName("NFTSourceEndCap")) {
    mSourceEndCapDesc = NParticleUtilsMP1::build_gen_description(tag->GetId(), areaId);
  }
  if (const CObjectTag* tag = gpResourceFactory->GetResourceIdByName("NFTTargetEndCap")) {
    mTargetEndCapDesc = NParticleUtilsMP1::build_gen_description(tag->GetId(), areaId);
  }
  SetWaterSortType(NGameWater::EWaterSortType(1));
}

CNewFlameThrowerMP1::~CNewFlameThrowerMP1() {}

rstl::optional_object< CAABox > CNewFlameThrowerMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}

void CNewFlameThrowerMP1::Touch(CActorMP1& actor, CStateManager& mgr) {}

void CNewFlameThrowerMP1::Think(float dt, CStateManager& mgr) {
  CWeaponMP1::Think(dt, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.SetEntityAreaId(*this, logic.GetCurrentAreaId());
  if (!mSmokeStarted && mMainSmoke.get() != nullptr) {
    mMainSmoke->Stop(NScriptEffect::kSB_Reset);
  }
  mSmokeStarted = false;
}

bool CNewFlameThrowerMP1::IsCreatingNewFlame() const {
  return mFlameState == kFS_FireStart || mFlameState == kFS_FireActive;
}

float CNewFlameThrowerMP1::UpdateFlameState(float dt, CStateManager& mgr) {
  bool activeLighting = false;
  switch (mFlameState) {
  case kFS_FireStart:
    mFlameState = kFS_FireActive;
    break;
  case kFS_FireActive:
    activeLighting = true;
    break;
  case kFS_FireStopTimer:
    activeLighting = true;
    mFlamesDoneTimer = dt * 4.f + mFlamesDoneTimer;
    if (mFlamesDoneTimer > 1.f) {
      mFlamesDoneTimer = 1.f;
      mFlameState = kFS_FireWaitForParticlesDone;
      mRenderAuxEffects = false;
    }
    break;
  case kFS_FireWaitForParticlesDone:
    mParticlesDoneTimer += dt;
    if (mParticlesDoneTimer > 0.1f && AreEffectsFinished()) {
      mFlameState = kFS_Default;
      Reset(mgr, true);
    }
    break;
  default:
    break;
  }
  if (activeLighting) {
    SetWorldDarkening(mgr, GameLogicMP1(mgr).GetPlayer()->GetAreaId(), 4.f, 0.9f);
  } else {
    SetWorldDarkening(mgr, GameLogicMP1(mgr).GetPlayer()->GetAreaId(), 1.f, 1.f);
  }
  return 0.f;
}

bool CNewFlameThrowerMP1::AreEffectsFinished() const {
  if (mMainFire.get() == nullptr || !mMainFire->IsSystemDeletable()) {
    return false;
  }
  if (mMainSmoke.get() != nullptr && !mMainSmoke->IsFinished()) {
    return false;
  }
  for (const rstl::single_ptr< CManagedEmitterEffectModule >& effect : mSourceEndCaps) {
    if (!effect->IsFinished()) {
      return false;
    }
  }
  for (const rstl::single_ptr< CManagedEmitterEffectModule >& effect : mTargetEndCaps) {
    if (!effect->IsFinished()) {
      return false;
    }
  }
  return true;
}

void CNewFlameThrowerMP1::Reset(CStateManager& mgr, bool deactivate) {
  if (mFiring) {
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skRumble, 1.f);
  }
  if (deactivate) {
    SetLightsActive(mgr, false);
    SetActive(false);
    mFlameState = kFS_Default;
    mParticlesDoneTimer = 0.f;
    mFlamesDoneTimer = 0.f;
  } else {
    mFlameState = kFS_FireStopTimer;
  }
  mFiring = false;
  mMainFire->SetParticleEmission(false, CParticleGen::kR_Yes);
  mSwooshCenter->SetParticleEmission(false, CParticleGen::kR_Yes);
  mSwooshFire->SetParticleEmission(false, CParticleGen::kR_Yes);
}

void CNewFlameThrowerMP1::SetWorldDarkening(CStateManager& mgr, TAreaId area, float speed, float target) {
  if (mActiveLighting && mCurrentLitArea != area && mCurrentLitArea != kInvalidAreaUniqueId) {
    const rstl::ncrc_ptr< CGameArea > litArea = mgr.AreaManager()->Area(mCurrentLitArea);
    if (litArea.get() != nullptr) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = litArea->GameLogicMP1();
      if (litArea->IsFullyLoaded()) {
        logic->SetSecondaryWorldLightFade(1.f, 1.f);
      }
    }
  }
  mCurrentLitArea = area;
  mActiveLighting = target != 1.f;
  if (mCurrentLitArea != kInvalidAreaUniqueId) {
    const rstl::ncrc_ptr< CGameArea > litArea = mgr.AreaManager()->Area(mCurrentLitArea);
    if (litArea.get() != nullptr) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = litArea->GameLogicMP1();
      if (litArea->IsFullyLoaded()) {
        logic->SetSecondaryWorldLightFade(speed, target);
      }
    }
  }
}

void CNewFlameThrowerMP1::UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  UpdateFlameState(dt, mgr);
  const CVector3f pos = xf.GetTranslation();
  const CTransform4f rotation = xf.GetRotation().AsOrthonormalized();
  NParticleUtilsMP1::elementgen_set_translation(*mMainFire, pos);
  NParticleUtilsMP1::elementgen_set_orientation(*mMainFire, rotation);
  NParticleUtilsMP1::swoosh_set_translation(*mSwooshCenter, pos);
  NParticleUtilsMP1::swoosh_set_orientation(*mSwooshCenter, rotation);
  NParticleUtilsMP1::swoosh_set_translation(*mSwooshFire, pos);
  NParticleUtilsMP1::swoosh_set_orientation(*mSwooshFire, rotation);
  mMainFire->SetGeneratorRateScalar(mRunningSlowish ? 0.5f : 1.f);
  NParticleUtilsMP1::particlegen_update(*mMainFire, dt);
  NParticleUtilsMP1::swoosh_update(*mSwooshCenter, dt);
  NParticleUtilsMP1::swoosh_update(*mSwooshFire, dt);
  rstl::reserved_vector< CSphere, 32 > collisions;
  DoCollisionCheck(mgr, collisions, dt);
  if (collisions.size() > 0) {
    TParticlePooledBuffer< SSwooshData >& nodes = mSwooshCenter->Nodes();
    SSwooshData* const endNode = nodes.get() + nodes.size();
    for (SSwooshData* node = nodes.get(); node != endNode; ++node) {
      if (node->mActive) {
        for (const CSphere& sphere : collisions) {
          if ((sphere.GetCenter() - node->mTranslation).MagSquared() < sphere.GetRadius() * sphere.GetRadius()) {
            mSwooshCenter->DeactivateNode(*node);
            break;
          }
        }
      }
    }
    const int count = mMainFire->GetParticleCount();
    for (int i = 0; i < count; ++i) {
      NParticle::CParticle& particle = mMainFire->Particle(i);
      for (const CSphere& sphere : collisions) {
        if ((sphere.GetCenter() - particle.mPos).MagSquared() < sphere.GetRadius() * sphere.GetRadius()) {
          particle.mEndTime = -1;
          break;
        }
      }
    }
  }
  mMainSmoke->UpdateEffects(mgr, dt);
  UpdateEndCaps(mgr, dt);
  if (mFlameState == kFS_FireActive) {
    const TParticlePooledBuffer< SSwooshData >& nodes = NParticleUtilsMP1::swoosh_get_swoosh_list(*mSwooshCenter);
    if (nodes.size() > 0) {
      const int step = nodes.size() / 2 * 3 / 2;
      const int index =
          (step + NParticleUtilsMP1::swoosh_get_current_emitter_index(*mSwooshCenter)) % nodes.size();
      const SSwooshData& node = nodes.get()[index];
      if (node.mActive) {
        const int next = (index + 1) % nodes.size();
        const CVector3f forward = node.mOrientation.BuildTransform4f().GetColumn(2);
        CVector3f delta = node.mTranslation - nodes.get()[next].mTranslation;
        delta -= CVector3f::Dot(delta, forward) * forward;
        const float rate = rstl::min_val(rstl::max_val(1.f, delta.Magnitude() * 30.f), mRunningSlowish ? 2.f : 4.f);
        mNumSmokeParticlesSpawned = rstl::max_val(mNumSmokeParticlesSpawned - 1, int(rate));
      }
    }
  }
  UpdateLights(mgr, dt);
}

bool CNewFlameThrowerMP1::DoCollisionCheck(CStateManager& mgr, rstl::reserved_vector< CSphere, 32 >& collisions,
                                           float dt) {
  bool collided = false;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CEntityGOC& entity = *GetOwnerGOC()->EntityGOC();
  mLastParticleCollisionLoc.clear();
  TParticlePooledBuffer< SSwooshData >& nodes = NParticleUtilsMP1::swoosh_swoosh_list(*mSwooshFire);
  mImpactTypes.assign(nodes.size(), kIT_None);
  TEntityList nearList;
  NPhysicsTypes::CPhysicsNearList physicsNearList;
  const int batchSize = rstl::max_val(nodes.size() / 4, 6);
  const int current = GetCurrentIndex(*mSwooshFire);
  for (int start = 0; start < nodes.size(); start += batchSize) {
    rstl::optional_object< CAABox > bounds;
    const int first = WrapIndex(current - start, nodes.size());
    const int end = start + batchSize < nodes.size() ? WrapIndex(first - batchSize, nodes.size()) : current;
    float radius = 0.f;
    for (int i = first; i != end; i = WrapIndex(i - 1, nodes.size())) {
      const SSwooshData& node = nodes.get()[i];
      if (node.mActive) {
        if (!bounds.valid()) {
          bounds = CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
        }
        bounds->AccumulateBounds(node.mTranslation);
        radius = rstl::max_val(node.mVelocity.MagSquared(), radius);
      }
    }
    radius = CMath::SqrtF(radius);
    if (!bounds.valid()) {
      continue;
    }
    radius += 0.1f;
    bounds->AccumulateBounds(bounds->GetMinPoint() - CVector3f(radius, radius, radius));
    bounds->AccumulateBounds(bounds->GetMaxPoint() + CVector3f(radius, radius, radius));
    logic.BuildNearList(nearList, *bounds, skDamageFilter, logic.GetPlayer());
    const CPhysicsWorld& world = *mgr.PhysicsWorld();
    physicsNearList.clear();
    NPhysicsCollision::FindOverlap(world, *bounds, logic.GetPlayer()->GetPhysicsObjectId(), physicsNearList);
    for (int i = first; i != end; i = WrapIndex(i - 1, nodes.size())) {
      SSwooshData& node = nodes.get()[i];
      if (i == current || !node.mActive) {
        continue;
      }
      const CSphere sphere(node.mTranslation, radius);
      const CCollidableSphere primitive(kInvalidUniqueId,
                                        NGamePhysicsUtilsMP1::TranslateMP1Material(CMaterialListMP1(kMT_Solid)),
                                        sphere, CCollidableSphere::kTB_Unknown0);
      TUniqueId firstCollision = kInvalidUniqueId;
      CCollisionInfoList list;
      CCollisionInfoListMP1 contacts;
      const bool hitWorld = NPhysicsCollision::GetCollision(world, primitive, CTransform4f::skIdentity,
                                                            physicsNearList, skWorldFilter, list);
      contacts = NGamePhysicsUtilsMP1::TranslateCollisionInfoList(kInvalidPhysicsObjectId, list);
      const bool hitObject = DynamicObjectCollision(mgr, nearList, primitive, firstCollision, contacts);
      if (contacts.GetCount() == 0 || (!hitWorld && !hitObject)) {
        continue;
      }
      mImpactTypes[i] = kIT_Front;
      mSwooshFire->DeactivateNode(node);
      collided = true;
      CCollisionInfoListMP1 filtered;
      GroupPositionFilter(contacts, filtered);
      CTransform4f impactXf = CTransform4f::skIdentity;
      CVector3f lastPoint(0.f, 0.f, 0.f);
      for (int j = 0; j < filtered.GetCount(); ++j) {
        const CCollisionInfoMP1& info = filtered.GetItem(j);
        const CSphere contactSphere(info.GetPoint(), mRunningSlowish ? 1.f : 0.75f);
        if (GetApproxNumSortedListPointsInSphere(contactSphere) < (mRunningSlowish ? 2 : 3)) {
          AddToSortedLists(info, 10);
          const CVector3f point = CalculateAdjustedImpactPosition(mgr, info.GetPoint(), node, physicsNearList);
          impactXf = CTransform4f::LookAt(point, point + info.GetNormalLeft(), CVector3f::skUpVector, 1.9073486e-06f);
          const float angle = CVector3f::GetAngleDiff(node.mVelocity, impactXf.GetColumn(2)) * 57.295776f;
          if (__builtin_fabsf(angle - 90.f) < 15.f) {
            mImpactTypes[i] = kIT_Side;
          }
          mSmokeStarted = true;
          mMainSmoke->Start(entity, mgr, NScriptEffect::kSB_Continue, mParticleData.mData, 2);
          mMainSmoke->SetupTransforms(impactXf);
          if (mRunningSlowish) {
            break;
          }
          lastPoint = info.GetPoint();
        }
        if (j > 2) {
          break;
        }
      }
      mLastParticleCollisionLoc = lastPoint;
      if (firstCollision != kInvalidUniqueId) {
        if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(firstCollision))) {
          if (CanDamage(*actor, mgr)) {
            logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), GetOwnerId(),
                              GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter(), node.mVelocity.AsNormalized(),
                              impactXf.GetTranslation(), true);
          }
        }
      }
      rstl::growable_reserved_vector< TUniqueId, 32 > seen;
      for (const CCollisionImpact& impact : list.GetImpacts()) {
        const CCollisionContact& contact = impact.GetOtherContact(primitive.GetScriptObjectId());
        const TUniqueId id = contact.GetScriptObjectId();
        if (rstl::find(seen.begin(), seen.end(), id) != seen.end()) {
          continue;
        }
        if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(id))) {
          if (CanDamage(*actor, mgr)) {
            const CVector3f point =
                CalculateAdjustedImpactPosition(mgr, contact.GetCollisionPoint(list), node, physicsNearList);
            logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), GetOwnerId(),
                              GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter(), node.mVelocity.AsNormalized(),
                              point, true);
            if (CPuddleSporeMP1* spore = TCastToPtr< CPuddleSporeMP1 >(logic.ObjectById(id))) {
              if (!spore->HitShell(point)) {
                spore->SetWasHit(true);
              }
            }
          } else if (const CCollisionActorMP1* part = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(id))) {
            if (CPuddleSporeMP1* spore = TCastToPtr< CPuddleSporeMP1 >(logic.ObjectById(part->GetOwnerId()))) {
              if (!spore->HitShell(
                      CalculateAdjustedImpactPosition(mgr, contact.GetCollisionPoint(list), node, physicsNearList))) {
                spore->SetWasHit(true);
              }
            }
          }
        }
        seen.push_back(id);
      }
      logic.ApplyDamageToWorld(mgr, GetOwnerId(), *this, node.mTranslation,
                               GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter());
      const SSwooshData& next = nodes.get()[WrapIndex(i + 1, nodes.size())];
      const int previous = WrapIndex(i - 1, nodes.size());
      const CVector3f& previousPos = previous != current ? nodes.get()[previous].mTranslation : node.mTranslation;
      const float nextDistance = (next.mTranslation - node.mTranslation).Magnitude();
      const float previousDistance = (previousPos - node.mTranslation).Magnitude();
      collisions.push_back(CSphere(node.mTranslation, CMath::FastMax(nextDistance * 0.5f, previousDistance * 0.5f)));
      if (collisions.size() == collisions.capacity()) {
        return true;
      }
    }
    static const CMaterialFilterMP1 skNonSolidFilter =
        CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_NonSolidDamageable, kMT_Projectile));
    logic.BuildNearList(nearList, *bounds, skNonSolidFilter, logic.GetPlayer());
    for (const TUniqueId id : nearList) {
      CEntityMP1* const object = logic.ObjectById(id);
      if (CSnakeWeedSwarmMP1* swarm = TCastToPtr< CSnakeWeedSwarmMP1 >(object)) {
        for (int i = first; i != end; i = WrapIndex(i - 1, nodes.size())) {
          if (i != current && nodes.get()[i].mActive) {
            const CSphere sphere(nodes.get()[i].mTranslation, radius);
            swarm->ScareSnakeWeeds(mgr, sphere.GetCenter(),
                                   __builtin_fmaxf(sphere.GetRadius(), 1.f) * swarm->GetWeaponDamageRadius());
          }
        }
      } else if (CTargetableProjectileMP1* projectile = TCastToPtr< CTargetableProjectileMP1 >(*object)) {
        if (projectile->GetHitProjectileOwner() != GetOwnerId()) {
          CSphere sphere(CVector3f(0.f, 0.f, 0.f), radius);
          for (int i = first; i != end; i = WrapIndex(i - 1, nodes.size())) {
            if (i != current && nodes.get()[i].mActive) {
              sphere = CSphere(nodes.get()[i].mTranslation, radius);
              const rstl::optional_object< CAABox > touchBounds = projectile->GetTouchBounds();
              if (touchBounds.valid() && NCollisionMP1::AABoxSphereIntersection(*touchBounds, sphere)) {
                projectile->SetHitProjectileOwner(GetOwnerId());
                projectile->Explode(projectile->GetTranslation(), CVector3f::skForwardVector, kWCR_OtherProjectile,
                                    mgr, *GetDamageVulnerability(), GetUniqueId());
                break;
              }
            }
          }
        }
      }
    }
    for (int i = first; i != end; i = WrapIndex(i - 1, nodes.size())) {
      const SSwooshData& node = nodes.get()[i];
      if (i != current && node.mActive) {
        CCollisionInfoListMP1 contacts;
        TUniqueId firstCollision = kInvalidUniqueId;
        const CSphere sphere(node.mTranslation, radius);
        const CCollidableSphere primitive(kInvalidUniqueId,
                                          NGamePhysicsUtilsMP1::TranslateMP1Material(CMaterialListMP1(kMT_Solid)),
                                          sphere, CCollidableSphere::kTB_Unknown0);
        DynamicObjectCollision(mgr, nearList, primitive, firstCollision, contacts);
        if (firstCollision != kInvalidUniqueId) {
          if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(firstCollision))) {
            if (CanDamage(*actor, mgr)) {
              logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), GetOwnerId(),
                                GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter(),
                                node.mVelocity.AsNormalized(), rstl::optional_object< CVector3f >(), true);
            }
          }
        }
      }
    }
  }
  RemoveDeadEntriesFromSortedLists();
  return collided;
}

// The next active node from start on, against the ring's direction, or -1. A guess at what the game inlines.
static inline int FindActiveNode(const TParticlePooledBuffer< SSwooshData >& nodes, int current, int start) {
  int i = start;
  while (!nodes.get()[i].mActive) {
    i = WrapIndex(i - 1, nodes.size());
    if (i == current || i == start) {
      return -1;
    }
  }
  return i;
}

static inline int FindLastActiveNode(const TParticlePooledBuffer< SSwooshData >& nodes, int current, int start) {
  int last = start;
  for (int i = WrapIndex(start - 1, nodes.size()); i != current && i != start; i = WrapIndex(i - 1, nodes.size())) {
    if (!nodes.get()[i].mActive) {
      break;
    }
    last = i;
  }
  return last;
}

void CNewFlameThrowerMP1::UpdateEndCaps(CStateManager& mgr, float dt) {
  mSegments.clear();
  const int current = GetCurrentIndex(*mSwooshFire);
  const TParticlePooledBuffer< SSwooshData >& nodes = NParticleUtilsMP1::swoosh_swoosh_list(*mSwooshFire);
  int start = current;
  while (mSegments.size() != mSegments.capacity()) {
    const int first = FindActiveNode(nodes, current, start);
    if (first == -1) {
      break;
    }
    const int last = FindLastActiveNode(nodes, current, first);
    if (first != last) {
      mSegments.push_back(SFlameSegment(first, last));
    }
    start = WrapIndex(last - 1, nodes.size());
    if (start == current) {
      break;
    }
  }
  int sources = 0;
  int targets = 0;
  if (!mSegments.empty()) {
    const CEntityGOC& entity = *GetOwnerGOC()->EntityGOC();
    for (const SFlameSegment& segment : mSegments) {
      if (segment.mFirst != current || !IsCreatingNewFlame()) {
        const SSwooshData& node = nodes.get()[segment.mFirst];
        const CTransform4f xf = node.mOrientation.BuildTransform4f(node.mTranslation);
        mSourceEndCaps[sources]->Start(entity, mgr, NScriptEffect::kSB_Continue, mParticleData.mData, 4);
        mSourceEndCaps[sources]->SetupTransforms(xf);
        ++sources;
      }
      const int previous = WrapIndex(segment.mLast - 1, nodes.size());
      if (previous == current || mImpactTypes[previous] == kIT_Side) {
        const SSwooshData& node = nodes.get()[segment.mLast];
        const CTransform4f xf = node.mOrientation.BuildTransform4f(node.mTranslation);
        mTargetEndCaps[targets]->Start(entity, mgr, NScriptEffect::kSB_Continue, mParticleData.mData, 4);
        mTargetEndCaps[targets]->SetupTransforms(xf);
        const CVector3f screen = mgr.DisplayManager()->ConvertToNormalizedSpace(mgr, node.mTranslation);
        const float distance =
            CMath::Clamp(0.f, CVector2f(screen.GetX(), screen.GetY()).Magnitude() * 100.f, 100.f);
        float scale = 1.f;
        if (distance > 4.5f) {
          scale = 0.01f;
        } else if (distance > 2.5f) {
          scale = CMath::Clamp(0.01f, (4.5f - distance) * 0.5f, 1.f);
        }
        CManagedEmitterEffectModule& effect = *mTargetEndCaps[targets];
        const float oldScale = effect.GetScale().GetZ();
        const float newScale = oldScale < scale ? CMath::FastMin(oldScale + dt * 4.f, scale) : scale;
        effect.SetScale(newScale * CVector3f::skOneVector);
        ++targets;
      }
    }
  }
  for (int i = sources; i < mSourceEndCaps.size(); ++i) {
    mSourceEndCaps[i]->Stop(NScriptEffect::kSB_Reset);
  }
  for (int i = targets; i < mTargetEndCaps.size(); ++i) {
    mTargetEndCaps[i]->Stop(NScriptEffect::kSB_Reset);
  }
  for (rstl::single_ptr< CManagedEmitterEffectModule >& effect : mSourceEndCaps) {
    effect->UpdateEffects(mgr, dt);
  }
  for (rstl::single_ptr< CManagedEmitterEffectModule >& effect : mTargetEndCaps) {
    effect->UpdateEffects(mgr, dt);
  }
}

void CNewFlameThrowerMP1::UpdateLights(CStateManager& mgr, float dt) {
  const TParticlePooledBuffer< SSwooshData >& nodes = NParticleUtilsMP1::swoosh_swoosh_list(*mSwooshFire);
  if (nodes.size() == 0 || mLights.empty()) {
    return;
  }
  const int current = NParticleUtilsMP1::swoosh_get_current_emitter_index(*mSwooshFire);
  const int stride = rstl::max_val(nodes.size() / mLights.size(), 2);
  const int previous = (current + nodes.size() - 1) % nodes.size();
  for (int i = 0, offset = 0; i < mLights.size(); ++i, offset += stride) {
    if (mLights[i].get() != nullptr) {
      const SSwooshData& node = nodes.get()[(previous + offset) % nodes.size()];
      bool active = true;
      if (offset >= nodes.size()) {
        active = false;
      }
      if (!node.mActive) {
        active = false;
      }
      mLights[i]->EnableSystemLights(active);
      if (active) {
        NParticleUtilsMP1::elementgen_set_global_translation(*mLights[i], node.mTranslation);
        mLights[i]->Update(dt, NParticle::TUpdateFlags(1));
      }
    }
  }
}

void CNewFlameThrowerMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  EnsureRendered(mgr, GetTranslation(), GetSortingBounds(mgr));
}

void CNewFlameThrowerMP1::Render(const CStateManager& mgr) const {
  if (!GetActive()) {
    return;
  }
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mSwooshCenter, 1.f);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mSwooshFire, 1.f);
  CGameRenderCommandState& commands = *GameLogicMP1(mgr).RenderCommandState();
  NParticleUtilsMP1::render_particle(mgr, commands, *mMainFire, 1.f);
  NParticleUtilsMP1::render_particle_effect_module(mgr, commands, *mMainSmoke);
  for (const rstl::single_ptr< CManagedEmitterEffectModule >& effect : mSourceEndCaps) {
    NParticleUtilsMP1::render_particle_effect_module(mgr, commands, *effect);
  }
  for (const rstl::single_ptr< CManagedEmitterEffectModule >& effect : mTargetEndCaps) {
    if (effect->GetScale().GetZ() > 0.01f) {
      NParticleUtilsMP1::render_particle_effect_module(mgr, commands, *effect);
    }
  }
  for (int i = 0; i < mLights.size(); ++i) {
    if (mLights[i].get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, commands, *mLights[i], 1.f);
    }
  }
}

void CNewFlameThrowerMP1::Fire(const CTransform4f& xf, CStateManager& mgr, bool unused) {
  SetActive(true);
  if (!mFiring) {
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skRumble, 1.f);
  }
  mFiring = true;
  mRenderAuxEffects = true;
  mFlameState = kFS_FireStart;
  CreateFlameParticles(mgr);
}

static inline CManagedEmitterEffectModule* BuildEffect(const CToken& desc,
                                                       const NScriptEffect::STransformEffectInfo& info) {
  return new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true, IAllocator::ECategory(0xf),
                                         nullptr)) CManagedEmitterEffectModule(desc, info, nullptr);
}

void CNewFlameThrowerMP1::CreateFlameParticles(CStateManager& mgr) {
  const CEntityGOC* const entity = GetOwnerGOC()->EntityGOC();
  CGameArea& area = *entity->GetArea();
  NScriptEffect::STransformEffectInfo info;
  info.mTransformType = 1;
  info.x4_0_ = false;
  mMainFire.reset(NParticleUtilsMP1::elementgen_build(
      area.GetSceneProxy(), mMainFireDesc, NParticleUtilsMP1::build_params(mgr, area, entity, mParticleData.mData)));
  mMainSmoke.reset(BuildEffect(mMainSmokeDesc, info));
  if (mSourceEndCapDesc.valid()) {
    for (int i = 0; i < 4; ++i) {
      mSourceEndCaps.emplace_back(BuildEffect(*mSourceEndCapDesc, info));
    }
  }
  if (mTargetEndCapDesc.valid()) {
    for (int i = 0; i < 4; ++i) {
      mTargetEndCaps.emplace_back(BuildEffect(*mTargetEndCapDesc, info));
    }
  }
  mSwooshCenter.reset(
      NParticleUtilsMP1::swoosh_build(mSwooshCenterDesc, area.GetSceneProxy(),
                                      NParticleUtilsMP1::build_params(mgr, area, entity, mParticleData.mData)));
  mSwooshCenter->MPT_SetAllowGaps(true);
  mSwooshFire.reset(
      NParticleUtilsMP1::swoosh_build(mSwooshFireDesc, area.GetSceneProxy(),
                                      NParticleUtilsMP1::build_params(mgr, area, entity, mParticleData.mData)));
  mSwooshFire->MPT_SetAllowGaps(true);
  CreateLights(mgr);
}

void CNewFlameThrowerMP1::SetLightsActive(CStateManager& mgr, bool active) {
  for (int i = 0; i < mLights.size(); ++i) {
    if (mLights[i].get() != nullptr) {
      mLights[i]->EnableSystemLights(active);
    }
  }
}

void CNewFlameThrowerMP1::CreateLights(CStateManager& mgr) {
  DestroyLights(mgr);
  if (!mLightDesc.valid()) {
    return;
  }
  const rstl::ncrc_ptr< const CGameArea > globalArea =
      mgr.AreaManager()->GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(globalArea->GetId());
  const CEntityMP1* const entity = GetOwnerGOC()->GetEntityMP1();
  mLights.reserve(5);
  for (int i = 0; i < 5; ++i) {
    mLights.push_back(rstl::single_ptr< CElementGen >(
        NParticleUtilsMP1::elementgen_build(area->GetSceneProxy(), *mLightDesc,
                                            NParticleUtilsMP1::build_params(mgr, *area, entity, mParticleData.mData))));
    mLights[i]->EnableSystemLights(true);
  }
}

void CNewFlameThrowerMP1::DestroyLights(CStateManager& mgr) {
  SetLightsActive(mgr, false);
  mLights.clear();
}

void CNewFlameThrowerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    SetThermalFlags(kTF_Hot);
    Think(PORT_TIME_STEP, mgr);
    GameLogicMP1(mgr).AddWeaponId(GetOwnerId(), GetType());
    break;
  case kSM_Deleted:
    if (mFiring) {
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skRumble, 1.f);
    }
    GameLogicMP1(mgr).RemoveWeaponId(GetOwnerId(), GetType());
    DestroyLights(mgr);
    if (mActiveLighting) {
      SetWorldDarkening(mgr, mCurrentLitArea, 1.f, 1.f);
    }
    break;
  default:
    break;
  }
  CGameProjectileMP1::AcceptScriptMsg(msg, sender, mgr);
}

bool CNewFlameThrowerMP1::DynamicObjectCollision(CStateManager& mgr, const TEntityList& nearList,
                                                 const CCollidableObject& primitive, TUniqueId& firstCollision,
                                                 CCollisionInfoListMP1& collisions) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CCollisionInfoList list;
  for (const TUniqueId& id : nearList) {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(id))) {
      if (TCastToPtr< CPhysicsActorMP1 >(actor) == nullptr) { // those are in the physics world
        const rstl::optional_object< CAABox > bounds = actor->GetTouchBounds();
        if (bounds.valid()) {
          const CCollidableAABox box(kInvalidUniqueId,
                                     NGamePhysicsUtilsMP1::TranslateMP1Material(CMaterialListMP1(kMT_Solid)), *bounds);
          if (CCollidableObject::GetCollision(primitive, CTransform4f::skIdentity, box, CTransform4f::skIdentity,
                                              skObjectFilter, list)) {
            firstCollision = id;
            collisions = NGamePhysicsUtilsMP1::TranslateCollisionInfoList(primitive.GetPhysicsObjectId(), list);
            return true;
          }
        }
      }
    }
  }
  return false;
}

// Puts collisions together that are close to each other.
void CNewFlameThrowerMP1::GroupPositionFilter(const CCollisionInfoListMP1& in, CCollisionInfoListMP1& out) {
  for (int i = 0; i < in.GetCount(); ++i) {
    const CCollisionInfoMP1& info = in.GetItem(i);
    bool found = false;
    for (int j = 0; j < out.GetCount(); ++j) {
      CCollisionInfoMP1& other = out.Item(j);
      if (close_enough(other.GetPoint(), info.GetPoint(), 0.1f) &&
          close_enough(other.GetNormalLeft().AsNormalized(), info.GetNormalLeft(), 1.2f)) {
        other.SetPoint((other.GetPoint() + info.GetPoint()) * 0.5f);
        other.SetMaterialLeft(other.GetMaterialLeft().Union(info.GetMaterialLeft()));
        // the game puts the right one there, too
        other.SetMaterialLeft(other.GetMaterialRight().Union(info.GetMaterialRight()));
        other.SetNormalLeft(other.GetNormalLeft() + info.GetNormalLeft());
        found = true;
        break;
      }
    }
    if (!found) {
      out.Add(info);
    }
  }
  for (int i = 0; i < out.GetCount(); ++i) {
    CCollisionInfoMP1& info = out.Item(i);
    info.SetNormalLeft(info.GetNormalLeft().AsNormalized());
    info.SetNormalRight(-info.GetNormalLeft());
  }
}

int CNewFlameThrowerMP1::GetApproxNumSortedListPointsInSphere(const CSphere& sphere) {
  if (mNewPointAdded) {
    for (int i = 0; i < 3; ++i) {
      rstl::vector< SSortedListEntry >& entries = mFlameContactPoints[i];
      rstl::sort(entries.begin(), entries.end());
    }
  }
  int count = 0x7fffffff;
  for (int i = 0; i < 3; ++i) {
    const rstl::vector< SSortedListEntry >& entries = mFlameContactPoints[i];
    const SSortedListEntry upper(sphere.GetCenter()[i] + sphere.GetRadius(), 0);
    const SSortedListEntry lower(sphere.GetCenter()[i] - sphere.GetRadius(), 0);
    count = rstl::min_val(
        count, int(rstl::upper_bound(entries.begin(), entries.end(), upper, rstl::less< SSortedListEntry >()) -
                   rstl::lower_bound(entries.begin(), entries.end(), lower, rstl::less< SSortedListEntry >())));
    if (count == 0) {
      break;
    }
  }
  return count;
}

void CNewFlameThrowerMP1::AddToSortedLists(const CCollisionInfoMP1& info, int time) {
  for (int i = 0; i < 3; ++i) {
    rstl::vector< SSortedListEntry >& entries = mFlameContactPoints[i];
    if (entries.size() == entries.capacity()) {
      entries.reserve(entries.capacity() > 0 ? entries.capacity() * 2 : 10);
    }
    entries.push_back(SSortedListEntry(info.GetPoint()[i], time));
  }
  mNewPointAdded = true;
}

// Our compiler would put this and CanDamage() into DoCollisionCheck(), the game's didn't.
[[gnu::noinline]] CVector3f
CNewFlameThrowerMP1::CalculateAdjustedImpactPosition(const CStateManager& mgr, const CVector3f& point,
                                                     const SSwooshData& swoosh,
                                                     const NPhysicsTypes::CPhysicsNearList& nearList) const {
  CVector3f impact = point;
  if (swoosh.mVelocity.IsNormalizable()) {
    NPhysicsCollision::SRayResult result;
    const float length = swoosh.mVelocity.Magnitude();
    const CVector3f direction = (1.f / length) * swoosh.mVelocity;
    const CFixedLengthRay ray(swoosh.mTranslation, AsUnitVector(direction), length);
    NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), nearList, ray, skWorldFilter, result);
    if (result.x0_ == NCollisionRayCast::kRR_Hit) {
      impact = swoosh.mTranslation + result.mDistance * direction;
    }
  }
  return 0.75f * swoosh.mTranslation + 0.25f * impact;
}

[[gnu::noinline]] bool CNewFlameThrowerMP1::CanDamage(CActorMP1& actor, CStateManager& mgr) {
  if (actor.GetDamageVulnerability()->GetVulnerability(GetCurrentDamageInfo().GetWeaponMode(),
                                                       CDamageVulnerabilityMP1::kRD_No) == kVN_PassThrough) {
    return false;
  }
  if (TCastToPtr< CScriptTriggerMP1 >(actor) != nullptr) {
    return CanCollideWithTrigger(actor, mgr).GetActorId() != kInvalidUniqueId;
  }
  if (TCastToPtr< CScriptPlatformMP1 >(actor) != nullptr || TCastToPtr< CCollisionActorMP1 >(actor) != nullptr ||
      TCastToPtr< CPuddleToadGammaMP1 >(actor) != nullptr) {
    return true;
  }
  return CanCollideWithGameObject(actor, mgr).GetActorId() != kInvalidUniqueId;
}

void CNewFlameThrowerMP1::RemoveDeadEntriesFromSortedLists() {
  for (int i = 0; i < 3; ++i) {
    rstl::vector< SSortedListEntry >& entries = mFlameContactPoints[i];
    int last = entries.size() - 1;
    for (int j = 0; j < entries.size(); ++j) {
      --entries[j].mRemainingTime;
      if (entries[j].mRemainingTime == 0) {
        entries[j] = entries[last];
        entries.pop_back();
        --last;
      }
    }
  }
}
