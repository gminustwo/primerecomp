#include "MetroidPrime/Enemies/CParasiteMP1.hpp"

#include "Collision/CCollidableAABoxMP1.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CCollisionInfoMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

#include <float.h>
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"

static inline float Squared(float v) { return v * v; }

static const float skAttackTime = 2.f * CMath::SqrtF(2.5f / 24.525002f);
static const float skAttackVelocity = 15.f / skAttackTime;
static const float skRetreatTime = 2.f * CMath::SqrtF(2.5f / 24.525002f);
static const float skRetreatVelocity = 3.f / skRetreatTime;
static const float skLookTrackingDistSq = 15.f * 15.f;
static const CStringHashedCase skIdleAnim = string_hashed_case_l("eyeBlink_additive_oculus");
static const CIncludeExcludeCollisionFilterMP1 skAnyFilter(CMaterialFilterMP1::skPassEverything);
static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

TUniqueId lastParasite = TUniqueId(0, 0);

CParasiteMP1::CParasiteMP1(
    CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info, const CTransform4f& xf,
    const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
    CBodyStateInfoMP1::EBodyType bodyType, float maxTelegraphReactDist, float advanceWpRadius,
    float f1, float alignAngVel, float f2, float stuckTimeThreshold, float collisionCloseMargin,
    float parasiteSearchRadius, float parasiteSeparationDist, float parasiteSeparationWeight,
    float parasiteAlignmentWeight, float parasiteCohesionWeight, float destinationSeekWeight,
    float forwardMoveWeight, float playerSeparationDist, float playerSeparationWeight,
    float playerObstructionMinDist, float haltDelay, bool disableMove, CWallCrawlerMP1::EType wType,
    const CDamageVulnerabilityMP1& dVuln, const CDamageInfoMP1& dInfo, CObjectId haltSfx,
    CObjectId getUpSfx, CObjectId crouchSfx, CObjectId id4, CObjectId id5, float iceZoomerJointHP,
    float touchScale, const CActorParametersMP1& aParams, float surfaceOffset, bool b1, bool b2)
: CWallCrawlerMP1(kPA_Parasite, flavor, info, xf, mData, pInfo, kMT_Flyer, kCT_Zero, bodyType,
                  aParams, CKnockBackMgrMP1::kCS_Small, collisionCloseMargin, alignAngVel,
                  advanceWpRadius, playerObstructionMinDist, wType, disableMove, touchScale,
                  surfaceOffset)
, mStateProgress(-1)
, x88c_(0.f, 0.f, 0.f)
, mTargetPos(0.f, 0.f, 0.f)
, mActiveSpeed(1.f)
, mTelegraphRemTime(0.f)
, mStuckTime(0.f)
, mLastStuckPos(CVector3f::skZeroVector)
, x8c8_(CObjectId::Invalid())
, mParasiteSeparationMove(0.f, 0.f, 0.f)
, mParasiteCohesionMove(0.f, 0.f, 0.f)
, mParasiteAlignmentMove(0.f, 0.f, 0.f)
, mOculusHaltDVuln(dVuln)
, mOculusHaltDInfo(dInfo)
, mIdleAnim(-1)
, mIdleAnimTime(2.f)
, mMaxTelegraphReactDist(maxTelegraphReactDist)
, x9fc_(f1)
, xa04_(f2)
, mStuckTimeThreshold(stuckTimeThreshold)
, mParasiteSearchRadius(parasiteSearchRadius)
, mParasiteSeparationDist(parasiteSeparationDist)
, mParasiteSeparationWeight(parasiteSeparationWeight)
, mParasiteAlignmentWeight(parasiteAlignmentWeight)
, mParasiteCohesionWeight(parasiteCohesionWeight)
, mDestinationSeekWeight(destinationSeekWeight)
, mForwardMoveWeight(forwardMoveWeight)
, mPlayerSeparationDist(playerSeparationDist)
, mPlayerSeparationWeight(playerSeparationWeight)
, mUnmorphedRadius(pInfo.GetHeight() / 2.f)
, mHaltDelay(haltDelay)
, mIceZoomerJointHP(iceZoomerJointHP)
, xa40_(0.f)
, xa44_(0.f)
, xa48_(0.f)
, xa4c_(0.f)
, xa50_(0.f)
, xa54_(0.f)
, xa58_(0.f)
, xa5c_(0.f)
, xa60_(0.f)
, mHaltSfx(haltSfx)
, mGetUpSfx(getUpSfx)
, mCrouchSfx(crouchSfx)
, mReceivedTelegraph(false)
, mJumpVelDirty(false)
, xa94_2_(false)
, mLanded(false)
, mOnGround(true)
, xa94_5_(false)
, mAttackOver(true)
, xa94_7_(false)
, mHalted(false)
, mOculusShotAt(false)
, mInJump(false)
, mHasCollisionActors(b1)
, mIgnoreHarmlessShots(b2) {
  SetCallTouch(false);
  switch (mWalkerType) {
  case kWT_Geemer:
    KnockBackCtrl().SetEnableFreeze(false);
  case kWT_Oculus:
    KnockBackCtrl().EnableKnockBackPhysics(false);
    break;
  case kWT_IceZoomer:
    x8c8_ = id5;
    break;
  default:
    break;
  }
  if (mWalkerType == kWT_Oculus) {
    KnockBackCtrl().SetEnableShock(false);
    KnockBackCtrl().SetEnableBurn(false);
    KnockBackCtrl().SetEnableBurnDeath(false);
    KnockBackCtrl().SetEnableExplodeDeath(false);
    KnockBackCtrl().Set_x82_0(false);
    mLookTracking = CLookTrackingMP1(*this, 45.f, 45.f, string_hashed_case_l("HeadTrackGrid"),
                                     string_hashed_case_l("HeadTrackGrid.X"),
                                     string_hashed_case_l("HeadTrackGrid.Y"),
                                     string_hashed_case_l("stabilizer_bind"), 1.f);
  }
}

void* CParasiteMP1::TypesMatch(int type) const {
  if (type == kTI_CParasiteMP1) {
    return const_cast< CParasiteMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CParasiteMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered: {
    BodyCtrl()->Activate(mgr);
    GameLogicMP1(mgr).ActiveParasites().push_back(GetUniqueId());
    CActorMP1::SetDrawShadow(false);
    mActiveSpeed = mSpeed;
    const CVector3f extent(GetColSphere().GetSphere().GetRadius(),
                           GetColSphere().GetSphere().GetRadius(),
                           GetColSphere().GetSphere().GetRadius());
    SetBoundingBox(mgr, CAABox(-extent, extent));
    lastParasite = GetUniqueId();
    if (mHasCollisionActors) {
      SetupCollisionActors(mgr);
    }
    if (mWalkerType == kWT_Oculus) {
      if (const CChar* character = Character()) {
        const rstl::optional_object< int > anim =
            character->GetInfo()->GetAnimIdByNameHash(skIdleAnim.GetHash());
        if (anim.valid()) {
          mIdleAnim = *anim;
          mIdleAnimTime = Area()->Random().RangeF(2.f, 4.f);
        }
      }
    }
    break;
  }
  case kSM_InitializedInArea:
    AddDoorRepulsors(mgr);
    break;
  case kSM_Deleted: {
    rstl::list< TUniqueId >& parasites = GameLogicMP1(mgr).ActiveParasites();
    for (auto it = parasites.begin(); it != parasites.end();) {
      if (*it == GetUniqueId()) {
        it = parasites.erase(it);
      } else {
        ++it;
      }
    }
  }
    if (mCollisionActorManager.get()) {
      RemoveCollisionActors(mgr);
    }
    break;
  case kSM_Jumped:
    if (mJumpVelDirty) {
      UpdateJumpVelocity(mgr);
      mJumpVelDirty = false;
    }
    break;
  case kSM_Activate:
    mDisableMove = false;
    if (mWalkerType == kWT_Parasite)
      BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    break;
  case kSM_InvulnDamage:
    if (mWalkerType == kWT_Oculus) {
      if (const CActorMP1* act =
              TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
        float distSq = (act->GetTranslation() - GetTranslation()).MagSquared();
        const rstl::optional_object< CAABox > boundsX = GetTouchBounds();
        const rstl::optional_object< CAABox > boundsY = GetTouchBounds();
        const rstl::optional_object< CAABox > boundsZ = GetTouchBounds();
        const float sizeX = boundsX->GetMaxPoint().GetX() - boundsX->GetMinPoint().GetX();
        const float sizeY = boundsY->GetMaxPoint().GetY() - boundsY->GetMinPoint().GetY();
        const float sizeZ = boundsZ->GetMaxPoint().GetZ() - boundsZ->GetMinPoint().GetZ();
        const float maxComp = rstl::max_val(rstl::max_val(sizeZ, sizeY), sizeX);
        float maxCompSq = maxComp * maxComp + 1.f;
        if (distSq < maxCompSq * maxCompSq)
          mOculusShotAt = true;
      }
    } else if (mIgnoreHarmlessShots) {
      if (const CGameProjectileMP1* projectile =
              TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
        if (projectile->GetCurrentDamageInfo().GetDamage(*GetDamageVulnerability()) <= 0.f) {
          mHitByPlayerProjectile = false;
        }
      }
    }
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorManager.get()) {
      mCollisionActorManager->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    break;
  }
}

void CParasiteMP1::AddDoorRepulsors(CStateManager& mgr) {
  {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = Area()->GameLogicMP1();
    const TPlatformAndDoorMP1List& doors = static_cast< const TPlatformAndDoorMP1List& >(
        *logic->GetGameObjectSmallList(kGOL_PlatformAndDoor));
    int count = 0;
    for (const IMP1EntityBaseGOC* it = doors.GetObjects().first(); it != nullptr;
         it = TPlatformAndDoorMP1List::TObjects::next(*it)) {
      if (const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(*it->GetEntityMP1())) {
        if (door->GetAreaId() == GetAreaId()) {
          ++count;
        }
      }
    }
    mDoorRepulsors.reserve(count);
  }
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = Area()->GameLogicMP1();
  const TPlatformAndDoorMP1List& doors = static_cast< const TPlatformAndDoorMP1List& >(
      *logic->GetGameObjectSmallList(kGOL_PlatformAndDoor));
  for (const IMP1EntityBaseGOC* it = doors.GetObjects().first(); it != nullptr;
       it = TPlatformAndDoorMP1List::TObjects::next(*it)) {
    if (const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(*it->GetEntityMP1())) {
      if (door->GetAreaId() == GetAreaId()) {
        const rstl::optional_object< CAABox > bounds = door->GetTouchBounds();
        if (bounds.valid()) {
          const float diagonal = (bounds->GetMinPoint() - bounds->GetMaxPoint()).Magnitude();
          mDoorRepulsors.push_back(CRepulsorMP1(bounds->GetCenterPoint(), 0.75f * diagonal));
        }
      }
    }
  }
}

void CParasiteMP1::PreThink(float dt, CStateManager& mgr) {
  CWallCrawlerMP1::PreThink(dt, mgr);
  mOculusShotAt = false;
}

void CParasiteMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive())
    return;

  ++mThinkCounter;
  if (mCollisionActorManager.get()) {
    UpdateCollisionActors(mgr, dt);
  }

  mPlayerObstructed = false;
  const auto area = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
  if (area->GetOcclusionState() != NGameAreaMP1::kOS_Visible)
    mPlayerObstructed = true;

  if (!mPlayerObstructed) {
    CVector3f plVec = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    float distance = (plVec - GetTranslation()).Magnitude();

    if (distance > mPlayerObstructionMinDist) {
      CRayCastResultMP1 res = GameLogicMP1(mgr).RayStaticIntersection(
          plVec, (GetTranslation() - plVec).AsNormalized(), distance, skAnyFilter);
      if (res.IsValid())
        mPlayerObstructed = true;
    }
  }

  if (mPlayerObstructed) {
    SetPhysicsActive(mgr, false);
    return;
  }

  SetPhysicsActive(mgr, !mAlignToFloor);

  if (!mDisableMove) {
    if (close_enough(GetBodyCtrl()->GetPercentageFrozen(), 0.f)) {
      static const float ksMinMoveDistance = 0.3f * dt * mSpeed;
      const CVector3f stuckDelta = GetTranslation() - mLastStuckPos;
      if (stuckDelta.MagSquared() < ksMinMoveDistance * dt)
        mStuckTime += dt;
      else
        mStuckTime = 0.f;

      mLastStuckPos = GetTranslation();
      if (mTelegraphRemTime > 0.f)
        mTelegraphRemTime -= dt;
      else
        mTelegraphRemTime = 0.f;
    }
  }

  if (mAlive) {
    CPlayerMP1* pl = GameLogicMP1(mgr).GetPlayer();
    bool useCollisionRadius =
        pl->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed || !mAttackOver;
    float radius = useCollisionRadius ? GetColSphere().GetSphere().GetRadius() : mUnmorphedRadius;

    const CVector3f extent(radius, radius, radius);
    CAABox aabox(GetTranslation() - extent, GetTranslation() + extent);
    rstl::optional_object< CAABox > plBox = pl->GetTouchBounds();

    if (plBox.valid() && plBox->DoBoundsOverlap(aabox)) {
      if (!mAttackOver) {
        mAttackOver = true;
        mLanded = false;
      }

      if (mCurDamageRemTime <= 0.f) {
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), pl->GetUniqueId(), GetUniqueId(),
                                      GetContactDamage(),
                                      NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
        mCurDamageRemTime = mDamageWaitTime;
      }
    }
  }

  CWallCrawlerMP1::Think(dt, mgr);

  if (!mDisableMove && close_enough(GetBodyCtrl()->GetPercentageFrozen(), 0.f)) {
    mSpeed = mActiveSpeed;
    if (mAlignToFloor) {
      AlignToFloor(mgr, GetColSphere().GetSphere().GetRadius(),
                   GetTranslation() + 2.f * (dt * GetVelocityWR(mgr)), dt);
    }
    mLanded = false;
  }

  if (mWalkerType == kWT_Oculus) {
    if (mIdleAnim != -1) {
      mIdleAnimTime -= dt;
      if (mIdleAnimTime <= 0.f) {
        if (CChar* character = Character()) {
          character->PlayAnim(CAnimPlaybackParms(uint(mIdleAnim), false));
        }
        mIdleAnimTime += Area()->Random().RangeF(2.f, 4.f);
      }
    }
    if (mLookTracking.valid()) {
      const bool tracking = mLookTracking->IsLookTracking();
      if ((GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <=
          skLookTrackingDistSq) {
        if (!tracking) {
          mLookTracking->StartLookTracking(false);
        }
      } else if (tracking) {
        mLookTracking->StopLookTracking();
      }
      mLookTracking->UpdateLookTracking(mgr, dt);
    }
  }
}

CAdvancementDeltas CParasiteMP1::VUpdateAnimation(float dt, CStateManager& mgr) {
  return UpdateAnimation(dt, mgr, true);
}

void CParasiteMP1::UpdateJumpVelocity(CStateManager& mgr) {
  SetConstantForceWR(mgr, CVector3f(-0.f, -GetWeight(mgr), 0.f));
  CVector3f velocity = CVector3f::skZeroVector;
  if (!mAttackOver) {
    float speed = skAttackVelocity;
    velocity = speed * GetTransform().GetColumn(2);
    velocity.SetY(0.5f * skAttackVelocity);
  } else {
    float speed = skRetreatVelocity;
    velocity = speed * GetTransform().GetColumn(2);
    velocity.SetY(0.5f * skRetreatVelocity);
  }
  float acceleration = GetConstantForceWR(mgr).GetY() / GetMass(mgr);
  const CVector3f& position = GetTranslation();
  float height = mTargetPos.GetY() - position.GetY();
  CVector3f delta(mTargetPos.GetX() - position.GetX(), 0.f, mTargetPos.GetZ() - position.GetZ());
  float distance = delta.Magnitude();
  if (distance > FLT_EPSILON) {
    delta *= 1.f / distance;
    float speed = CVector3f::Dot(delta, velocity);
    if (speed > FLT_EPSILON) {
      float time = 0.f;
      bool below = height < 0.f;
      float positiveRoot, negativeRoot;
      if (CSteeringBehaviorsMP1::SolveQuadratic(acceleration, velocity.GetY(), -height,
                                                positiveRoot, negativeRoot)) {
        time = below ? negativeRoot : positiveRoot;
      }
      if (!below) {
        time += distance / speed;
      }
      if (time < 10.f) {
        velocity = distance / time * delta;
        velocity.SetY(height / time + -0.5f * acceleration * time);
      }
    }
  }
  SetVelocityWR(mgr, velocity);
}

CVector3f CParasiteMP1::GetAimPosition(const CStateManager& mgr, float p2) const {
  return GetTranslation();
}

void CParasiteMP1::ThinkAboutMove(CStateManager& mgr, float dt) {
  if (!GetMaterialList().HasMaterial(kMT_GroundCollider))
    CPatternedMP1::ThinkAboutMove(mgr, dt);
}

bool CParasiteMP1::Stuck(CStateManager& mgr, float p2) { return mStuckTime > mStuckTimeThreshold; }

bool CParasiteMP1::AttackOver(CStateManager& mgr, float p2) { return mAttackOver; }

bool CParasiteMP1::ShotAt(CStateManager& mgr, float p2) {
  if (mWalkerType != kWT_Oculus)
    return mHitByPlayerProjectile;
  return mOculusShotAt;
}

bool CParasiteMP1::CloseToWall(CStateManager& mgr) {
  const CAABox bounds = GetBoundingBox();
  const float margin = GetColSphere().GetSphere().GetRadius() + mCollisionCloseMargin;
  const CAABox expanded(bounds.GetMinPoint() - margin * CVector3f::skOneVector,
                        bounds.GetMaxPoint() + margin * CVector3f::skOneVector);
  return NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), expanded,
                                                          skSolidFilter);
}

void CParasiteMP1::CollidedWith(const TUniqueId& uid, const CCollisionInfoListMP1& list,
                                CStateManager& mgr) {
  static const CMaterialListMP1 testList = CMaterialListMP1(kMT_Player, kMT_Character);
  if (mInJump) {
    for (int i = 0; i < list.GetCount(); ++i) {
      const CCollisionInfoMP1& info = list.GetItem(i);
      if (!mAlignToFloor && !testList.SharesMaterials(info.GetMaterialLeft())) {
        const CVector3f normal = info.GetNormalLeft();
        AlignToPlane(mgr, static_cast< const CUnitVector3f& >(normal), 360.f);
        Stop(mgr);
        SetVelocityWR(mgr, CVector3f::skZeroVector);
        mLanded = true;
        mOnGround = true;
      }
    }
  }
}

TUniqueId CParasiteMP1::RecursiveFindClosestWayPoint(CStateManager& mgr, TUniqueId id,
                                                     float& dist) const {
  TUniqueId ret = id;
  CScriptWaypointMP1* wp = TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id));
  if (!wp)
    return ret;
  wp->SetActive(false);
  dist = (wp->GetTranslation() - GetTranslation()).MagSquared();
  for (auto it = (wp->GetConnectionList().begin()); it != wp->GetConnectionList().end(); ++it) {
    const SConnection& conn = *it;
    if (wp->IsMP1Connection(mgr, conn, kSS_Arrived, kSM_Next, true)) {
      TUniqueId nextId = GameLogicMP1(mgr).GetIdForScript(conn.mTarget);
      if (nextId != kInvalidUniqueId) {
        if (const CScriptWaypointMP1* wp2 =
                TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(nextId))) {
          if (wp2->GetActive()) {
            float nextDist;
            TUniqueId closestWp = RecursiveFindClosestWayPoint(mgr, nextId, nextDist);
            if (nextDist < dist) {
              dist = nextDist;
              ret = closestWp;
            }
          }
        }
      }
    }
  }
  wp->SetActive(true);
  return ret;
}

TUniqueId CParasiteMP1::GetClosestWaypointForState(EScriptObjectState state,
                                                   CStateManager& mgr) const {
  float minDist = FLT_MAX;
  TUniqueId ret = kInvalidUniqueId;
  for (auto it = (GetConnectionList().begin()); it != GetConnectionList().end(); ++it) {
    const SConnection& conn = *it;
    if (IsMP1Connection(mgr, conn, state, kSM_Follow, true)) {
      TUniqueId id = GameLogicMP1(mgr).GetIdForScript(conn.mTarget);
      float dist;
      TUniqueId closestWp = RecursiveFindClosestWayPoint(mgr, id, dist);
      if (dist < minDist) {
        minDist = dist;
        ret = closestWp;
      }
    }
  }
  return ret;
}

bool CParasiteMP1::AnimOver(CStateManager& mgr, float p2) { return mStateProgress == 2; }

bool CParasiteMP1::Landed(CStateManager& mgr, float p2) { return mLanded; }

bool CParasiteMP1::HitSomething(CStateManager& mgr, float p2) {
  if (mThinkCounter & 0x1)
    return true;
  return mTumbleAngle < 270.f && CloseToWall(mgr);
}

bool CParasiteMP1::ShouldAttack(CStateManager& mgr, float arg) {
  bool shouldAttack = false;
  if (mReceivedTelegraph && mTelegraphRemTime > 0.1f)
    shouldAttack = true;
  return !TooClose(mgr, arg) && InMaxRange(mgr, arg) &&
         (shouldAttack || InDetectionRange(mgr, 0.f));
}

void CParasiteMP1::Generate(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProgress = 0;
    break;
  case kStateMsg_Update:
    switch (mStateProgress) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate)
        mStateProgress = 1;
      else
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Zero, CVector3f::skZeroVector, false, false));
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate)
        mStateProgress = 2;
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CParasiteMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProgress = 0;
    SendScriptMsgs(kSS_DeactivateState, mgr, kSM_None);
    GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
    break;
  case kStateMsg_Update:
    switch (mStateProgress) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate)
        mStateProgress = 1;
      else
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_One, CVector3f::skZeroVector, false, false));
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CParasiteMP1::Run(CStateManager& mgr, EStateMsg p2, float p3) {}

void CParasiteMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    xa94_2_ = true;
    mAlignToFloor = true;
    if (mWalkerType == kWT_Parasite)
      BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    SetPhysicsActive(mgr, false);
    break;
  case kStateMsg_Update:
    UpdatePFDestination(mgr);
    DoFlockingBehavior(mgr);
    break;
  case kStateMsg_Deactivate:
    SetPhysicsActive(mgr, true);
    mAlignToFloor = false;
    xa94_2_ = false;
    break;
  default:
    break;
  }
}

void CParasiteMP1::Jump(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    AddMaterial(kMT_GroundCollider, mgr);
    SetConstantForceWR(mgr, CVector3f(0.f, -GetWeight(mgr), 0.f));
    mOnGround = false;
    mAlignToFloor = false;
    mLanded = false;
    mInJump = true;
    break;
  case kStateMsg_Update:
    SetConstantForceWR(mgr, CVector3f(0.f, -GetWeight(mgr), 0.f));
    break;
  case kStateMsg_Deactivate:
    RemoveMaterial(kMT_GroundCollider, mgr);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    mOnGround = true;
    mLanded = false;
    mInJump = false;
    break;
  }
}

void CParasiteMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    TUniqueId wpId = GetClosestWaypointForState(kSS_Patrol, mgr);
    if (wpId != kInvalidUniqueId)
      mDestObj = wpId;
    break;
  }
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Update:
    break;
  }
}

void CParasiteMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    xa94_2_ = true;
    mAlignToFloor = true;
    if (!mDisableMove && mWalkerType == kWT_Parasite)
      BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    mHasAlignSurface = false;
    SetPhysicsActive(mgr, false);
    break;
  case kStateMsg_Update: {
    const float& pause = mPatrolPauseRemTime;
    if (pause > 0.f) {
      mPatrolPauseRemTime -= dt;
      if (mPatrolPauseRemTime <= 0.f) {
        if (mWalkerType == kWT_Parasite)
          BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
        mPatrolPauseRemTime = 0.f;
      }
    }
    UpdateWPDestination(mgr);
    if (mPatrolPauseRemTime <= 0.f && !mDisableMove)
      DoFlockingBehavior(mgr);
    break;
  }
  case kStateMsg_Deactivate:
    mAlignToFloor = false;
    SetPhysicsActive(mgr, true);
    break;
  default:
    break;
  }
}

void CParasiteMP1::FaceTarget(CVector3f target) {
  CVector3f delta = target - GetTranslation();
  delta.SetY(0.f);
  CQuaternion rotation = CQuaternion::LookAt(CUnitVector3f(0.f, 0.f, 1.f), CUnitVector3f(delta),
                                             CRelAngle::FromDegrees(360.f));
  SetTransform(rotation.BuildTransform4f(GetTranslation()));
}

void CParasiteMP1::Attack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    mTelegraphRemTime = 0.f;
    CRandom16& random = Area()->Random();
    const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
    if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
      const CVector3f position = player->GetTranslation();
      const float x = random.Float() - 0.5f;
      const float z = random.Float() - 0.5f;
      const float y = random.Float() - 0.5f;
      mTargetPos = position + 0.5f * CVector3f(-x, y, z);
    } else {
      const CVector3f position = GetTranslation();
      const CVector3f playerPosition = player->GetTranslation();
      const float x = random.Float() - 0.5f;
      const float z = random.Float() - 0.5f;
      const float y = random.Float() + 0.5f;
      mTargetPos = position +
                   15.f * (playerPosition + CVector3f(-x, y, z) - GetTranslation()).AsNormalized();
    }
    FaceTarget(mTargetPos);
    mStateProgress = 0;
    mAttackOver = false;
    mReceivedTelegraph = false;
    mOnGround = false;
    break;
  }
  case kStateMsg_Update:
    switch (mStateProgress) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Jump) {
        mStateProgress = 1;
      } else {
        mJumpVelDirty = true;
        FaceTarget(mTargetPos);
        BodyCtrl()->CommandMgr().DeliverCmd(CBCJumpCmdMP1(mTargetPos, pas::kJT_Normal));
      }
      break;
    case 1:
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mOnGround = true;
    mAttackOver = true;
    break;
  default:
    break;
  }
}

void CParasiteMP1::Retreat(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f dir = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    dir.SetY(0.f);
    if (dir.IsNormalizable())
      dir = dir.AsNormalized();
    else
      dir = GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2);
    mTargetPos = GetTranslation() - dir * 3.f;
    FaceTarget(mTargetPos);
    mStateProgress = 0;
    mLanded = false;
    mOnGround = false;
    mJumpVelDirty = true;
    BodyCtrl()->CommandMgr().DeliverCmd(CBCJumpCmdMP1(mTargetPos, pas::kJT_One));
    break;
  }
  case kStateMsg_Update:
    mSpeed = 1.f;
    break;
  case kStateMsg_Deactivate:
    mOnGround = true;
    break;
  }
}

void CParasiteMP1::TargetPlayer(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mTargetPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation() + CVector3f(-0.f, 1.5f, 0.f);
    break;
  case kStateMsg_Update:
    BodyCtrl()->FaceDirection3D(
        mgr, ProjectVectorToPlane(mTargetPos - GetTranslation(), GetTransform().GetColumn(1)),
        GetTransform().GetColumn(2), 2.f);
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CParasiteMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  Stop(mgr);
  TelegraphAttack(mgr, kStateMsg_Activate, 0.f);
  SetConstantForceWR(mgr, CVector3f(0.f, -GetWeight(mgr), 0.f));
  CPatternedMP1::Death(mgr, direction, state);
}

void CParasiteMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    rstl::list< TUniqueId >& parasites = GameLogicMP1(mgr).ActiveParasites();
    for (auto it = (parasites.begin()); it != parasites.end();) {
      CParasiteMP1* other = TCastToPtr< CParasiteMP1 >(GameLogicMP1(mgr).ObjectById(*it));
      if (!other) {
        it = parasites.erase(it);
        continue;
      }
      if (other != this && other->IsAlive() &&
          (other->GetTranslation() - GetTranslation()).MagSquared() <
              mMaxTelegraphReactDist * mMaxTelegraphReactDist) {
        other->mReceivedTelegraph = true;
        other->mTelegraphRemTime = Area()->Random().Float() * 0.5f + 0.5f;
        other->mTargetPos = GetTranslation();
      }
      ++it;
    }
    mHitByPlayerProjectile = false;
    break;
  }
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Update:
    break;
  }
}

void CParasiteMP1::Halt(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateMachineState.SetDelay(mHaltDelay);
    mAnimState = kAS_Ready;
    mHalted = true;
    mAlignToFloor = true;
    if (mWalkerType == kWT_Geemer) {
      NMP1AudioUtils::CSfxManager::AddEmitter(mHaltSfx, *GetOwnerGOC(), GetAudioEmitterTransform(),
                                              CVector3f::skZeroVector, true, false, 0x7f, 0);
      NMP1AudioUtils::CSfxManager::AddEmitter(mCrouchSfx, *GetOwnerGOC(),
                                              GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                              true, false, 0x7f, 0);
    }
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_LoopReaction, &CPatternedMP1::TryLoopedReaction, 1);
    mHitByPlayerProjectile = false;
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    mAnimState = kAS_NotReady;
    mHalted = false;
    mAlignToFloor = false;
    break;
  default:
    break;
  }
}

void CParasiteMP1::Crouch(CStateManager& mgr, EStateMsg msg, float p3) {
  if (msg == kStateMsg_Activate) {
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    if (mWalkerType == kWT_Geemer)
      NMP1AudioUtils::CSfxManager::AddEmitter(mCrouchSfx, *GetOwnerGOC(),
                                              GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                              true, false, 0x7f, 0);
  }
}

void CParasiteMP1::GetUp(CStateManager& mgr, EStateMsg msg, float p3) {
  if (msg == kStateMsg_Activate) {
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    if (mWalkerType == kWT_Geemer)
      NMP1AudioUtils::CSfxManager::AddEmitter(mGetUpSfx, *GetOwnerGOC(), GetAudioEmitterTransform(),
                                              CVector3f::skZeroVector, true, false, 0x7f, 0);
  }
}

void CParasiteMP1::Touch(CActorMP1& actor, CStateManager& mgr) { CPatternedMP1::Touch(actor, mgr); }

void CParasiteMP1::UpdatePFDestination(CStateManager& mgr) {}

void CParasiteMP1::DoFlockingBehavior(CStateManager& mgr) {
  CVector3f upVec = GetTransform().GetColumn(1);
  rstl::reserved_vector< TUniqueId, 1024 > parasiteList;
  float radius = mParasiteSearchRadius;
  const CVector3f position = GetTranslation();
  CAABox aabb(position - CVector3f(radius, radius, radius),
              position + CVector3f(radius, radius, radius));
  if ((mThinkCounter % 6) == 0) {
    rstl::reserved_vector< TUniqueId, 1024 > nearList;
    nearList.clear();
    static const CMaterialFilterMP1 filter =
        CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
    CParasiteMP1* closestParasite = nullptr;
    float minDistSq = 2.f + mParasiteSeparationDist * mParasiteSeparationDist;
    GameLogicMP1(mgr).BuildNearList(nearList, aabb, filter, nullptr);
    for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
      if (CParasiteMP1* parasite = TCastToPtr< CParasiteMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
        if (parasite->GetUniqueId() != GetUniqueId() && parasite->IsAlive()) {
          parasiteList.push_back(parasite->GetUniqueId());
          float distSq = (parasite->GetTranslation() - GetTranslation()).MagSquared();
          if (distSq < minDistSq) {
            minDistSq = distSq;
            closestParasite = parasite;
          }
        }
      }
    }
    if (closestParasite && mParasiteSeparationWeight > 0.f && mParasiteSeparationDist > 0.f)
      mParasiteSeparationMove =
          mSteeringBehaviors.Separation(*this, closestParasite->GetTranslation(),
                                        mParasiteSeparationDist) *
          mActiveSpeed;
    else
      mParasiteSeparationMove = CVector3f::skZeroVector;
    mParasiteCohesionMove =
        mSteeringBehaviors.Cohesion(*this, parasiteList, 0.6f, mgr) * mActiveSpeed;
    mParasiteAlignmentMove = mSteeringBehaviors.Alignment(*this, parasiteList, mgr) * mActiveSpeed;
  }

  if ((GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
      mPlayerSeparationDist * mPlayerSeparationDist) {
    const CVector3f playerSeparation =
        ProjectVectorToPlane(
            mSteeringBehaviors.Separation(*this, GameLogicMP1(mgr).GetPlayer()->GetTranslation(),
                                          mPlayerSeparationDist),
            upVec) *
        mActiveSpeed;
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(playerSeparation, CVector3f::skZeroVector, mPlayerSeparationWeight));
  }

  if (!(mParasiteSeparationMove == CVector3f::skZeroVector)) {
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(ProjectVectorToPlane(mParasiteSeparationMove, upVec),
                            CVector3f::skZeroVector, mParasiteSeparationWeight));
  }

  for (auto it = (mDoorRepulsors.begin()); it != mDoorRepulsors.end(); ++it) {
    const CRepulsorMP1& r = *it;
    if ((r.GetPos() - GetTranslation()).MagSquared() < r.GetRadius() * r.GetRadius()) {
      const CVector3f doorSeparation =
          mSteeringBehaviors.Separation(*this, r.GetPos(), r.GetRadius()) * mActiveSpeed;
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
          ProjectVectorToPlane(doorSeparation, upVec), CVector3f::skZeroVector, 1.f));
    }
  }

  if (mTelegraphRemTime <= 0.f) {
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(ProjectVectorToPlane(mParasiteCohesionMove, upVec),
                            CVector3f::skZeroVector, mParasiteCohesionWeight));
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(ProjectVectorToPlane(mParasiteAlignmentMove, upVec),
                            CVector3f::skZeroVector, mParasiteAlignmentWeight));
    static const float skMinSeekSq = Squared(0.05f);
    CVector3f seek = ProjectVectorToPlane(mSteeringBehaviors.Seek(*this, mDestPos), upVec);
    if (!close_enough(seek, CVector3f::skZeroVector, 0.0001f) && seek.MagSquared() < skMinSeekSq) {
      seek = 0.05f * seek.AsNormalized();
    }
    const CVector3f move = seek * mActiveSpeed;
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, mDestinationSeekWeight));
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
        GetTransform().GetColumn(2) * mActiveSpeed, CVector3f::skZeroVector, mForwardMoveWeight));
  }
}

void CParasiteMP1::Render(const CStateManager& mgr) const { CWallCrawlerMP1::Render(mgr); }

const CDamageVulnerabilityMP1* CParasiteMP1::GetDamageVulnerability() const {
  switch (mWalkerType) {
  case kWT_Oculus:
    if (mHalted)
      return &mOculusHaltDVuln;
    break;
  case kWT_IceZoomer:
    if (!mVulnerable)
      return &CDamageVulnerabilityMP1::sImmuneVulnerability;
    break;
  default:
    break;
  }
  return CAiMP1::GetDamageVulnerability();
}

CDamageInfoMP1 CParasiteMP1::GetContactDamage() const {
  switch (mWalkerType) {
  case kWT_Oculus:
    if (mHalted)
      return mOculusHaltDInfo;
    return CPatternedMP1::GetContactDamage();
  default:
    return CPatternedMP1::GetContactDamage();
  }
}

void CParasiteMP1::SetupCollisionActors(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > descs;
  descs.reserve(2);
  const CAnimDataMP1* const animData = GetAnimationData();
  const rstl::string name = rstl::string_l("root");
  const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
      animData->GetLocatorSegId(name), 0.75f * GetColSphere().GetSphere().GetRadius(),
      name, 0.001f);
  descs.push_back(desc);
  mCollisionActorManager.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), descs, GetActive()));
  mCollisionActorManager->AddMaterialList(mgr, CMaterialListMP1(kMT_ProjectilePassthrough));
  mCollisionActorManager->SetMaterialFilter(
      mgr, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player)));
}

void CParasiteMP1::RemoveCollisionActors(CStateManager& mgr) {
  mCollisionActorManager->Destroy(mgr);
}

void CParasiteMP1::SetCollisionActorHealthAndVulnurability(CStateManager& mgr,
                                                           const CDamageVulnerabilityMP1& dVuln,
                                                           const CHealthInfoMP1& hInfo) {
  for (uint i = 0; i < mCollisionActorManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& cDesc =
        mCollisionActorManager->GetCollisionDescFromIndex(i);
    const TUniqueId id = cDesc.mActorId;
    if (CCollisionActorMP1* const act =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      act->SetDamageVulnerability(dVuln);
      *act->HealthInfo(mgr) = hInfo;
    }
  }
}

void CParasiteMP1::UpdateCollisionActors(CStateManager& mgr, float dt) {
  mCollisionActorManager->Update(dt, mgr, CCollisionActorManagerMP1::kUO_WorldSpace);
}

void CParasiteMP1::MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound playSound) {
  CPatternedMP1::MassiveDeath(mgr, playSound);
}

void CParasiteMP1::MassiveFrozenDeath(CStateManager& mgr) {
  CPatternedMP1::MassiveFrozenDeath(mgr);
}

bool CParasiteMP1::IsOnGround() const { return mOnGround; }

CParasiteMP1::~CParasiteMP1() {}
