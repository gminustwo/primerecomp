#include "MetroidPrime/Enemies/CTryclopsMP1.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollidableSphereMP1.hpp"
#include "Collision/CCollisionPrimitiveMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CBombMP1.hpp"
#include "libm.h"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

const CDamageVulnerabilityMP1 CTryclopsMP1::skPowerBombVulnerability = CDamageVulnerabilityMP1(
    kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Normal, kVN_Deflect,
    kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
    kVN_Deflect, kDT_None);

const CVector3f CTryclopsMP1::kBombPosOffset(-0.f, -0.3f, 0.f);
const char* const CTryclopsMP1::kMouthLctr = "ballGrab_locator";
const char* CTryclopsMP1::skLockOnLctr = "Skeleton_Root";

static const CIncludeExcludeCollisionFilterMP1 skAnyFilter(CMaterialFilterMP1::skPassEverything);
static const CIncludeExcludeCollisionFilterMP1 skBallFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough)));
static const CIncludeExcludeCollisionFilterMP1 skVortexFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_Character, kMT_Player, kMT_ProjectilePassthrough)));

CTryclopsMP1::CTryclopsMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                           const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                           const CActorParametersMP1& actParms, float suckForceMultiplier,
                           float suckAngle, float suckRange, float launchSpeed)
: CPatternedMP1(kPA_Tryclops, kFT_Zero, info, xf, mData, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Small)
, mPathFindSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mPlayerRotation(CTransform4f::skIdentity)
, mPlayerTransform(CTransform4f::skIdentity)
, mSuckForceMultiplier(suckForceMultiplier)
, mMinSuckAngleProj(cosf(CRelAngle::FromDegrees(suckAngle * 0.5f).AsRadians()))
, mSuckRange(suckRange)
, mLaunchSpeed(launchSpeed)
, mIgnoreMorphballTimer(0.f)
, x96c_(0)
, mBombId(kInvalidUniqueId)
, x974_(kInvalidUniqueId)
, mShotTarget(false)
, mTargetingBomb(false)
, mVulnerable(false)
, mDizzy(false)
, mBallCloseToCollision(false) {
  SetDrawShadow(false);
  EnableDualRenderMode();
  KnockBackCtrl().EnableKnockBackPhysics(false);
  mLookAtDeathDir = false;
}

CTryclopsMP1::~CTryclopsMP1() {}

void* CTryclopsMP1::TypesMatch(int type) const {
  if (type == kTI_CTryclopsMP1) {
    return const_cast< CTryclopsMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CTryclopsMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    break;
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPathFindSearch.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
  } break;
  }
}

bool CTryclopsMP1::InMaxRange(CStateManager& mgr, float arg) {
  if (mBombId != kInvalidUniqueId) {
    return true;
  }

  const float detectionRange = mDetectionRange;
  const float detectionHeight = mDetectionHeightRange;
  float nearestDistSq = detectionRange * detectionRange;
  const float heightSq = detectionHeight * detectionHeight;
  const float negRange = -detectionRange;
  const CAABox bounds(GetTranslation() + CVector3f(negRange, 0.f, negRange),
                      GetTranslation() +
                          CVector3f(detectionRange, detectionHeight, detectionRange));
  TEntityList nearList;
  GameLogicMP1(mgr).BuildNearList(
      nearList, bounds, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Bomb)), this);
  mBombId = kInvalidUniqueId;
  for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
    if (const CBombMP1* const bomb =
            TCastToConstPtr< CBombMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
      if (!bomb->IsBeingDragged()) {
        const CVector3f delta = bomb->GetTranslation() - GetTranslation();
        const float distSq = delta.MagSquared();
        if (distSq < nearestDistSq && distSq > 6.25f) {
          bool inHeightRange = true;
          if (detectionHeight > 0.f) {
            inHeightRange = delta.GetY() * delta.GetY() < heightSq;
          }
          if (inHeightRange &&
              mPathFindSearch.OnPath(bomb->GetTranslation()) == CPathFindSearchMP1::kR_Success) {
            mBombId = bomb->GetUniqueId();
            nearestDistSq = distSq;
          }
        }
      }
    }
  }

  if (mBombId != kInvalidUniqueId) {
    if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
      if (!bomb->IsDetonated()) {
        bomb->SetFuseDisabled(true);
        bomb->SetIsBeingDragged(true);
      }
      return true;
    }
  }

  return false;
}

bool CTryclopsMP1::InDetectionRange(CStateManager& mgr, float arg) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const bool unattached = player.GetAttachedActor() == kInvalidUniqueId;
  const bool ignore = mIgnoreMorphballTimer > 0.f;
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed && unattached && !ignore &&
      CPatternedMP1::InDetectionRange(mgr, arg)) {
    return mPathFindSearch.OnPath(player.GetBallPosition()) == CPathFindSearchMP1::kR_Success;
  }
  return false;
}

void CTryclopsMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  if (mAlive && mIgnoreMorphballTimer > 0.f) {
    mIgnoreMorphballTimer -= dt;
  }
  mBallCloseToCollision = false;
  if (GameLogicMP1(mgr).GetPlayer()->GetAttachedActor() == GetUniqueId()) {
    mBallCloseToCollision = BallCloseToCollision(mgr);
    if (!mDizzy) {
      mDizzy =
          GameLogicMP1(mgr).GetPlayer()->GetControllerJostleRate() == 1.f && !mBallCloseToCollision;
    }
  }
}

void CTryclopsMP1::TargetCover(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    if (mBombId != kInvalidUniqueId) {
      if (const CBombMP1* bomb =
              TCastToConstPtr< CBombMP1 >(GameLogicMP1(mgr).GetObjectById(mBombId))) {
        SetDestPos(bomb->GetTranslation());
      } else {
        mBombId = kInvalidUniqueId;
      }
    }
    break;
  }
}

bool CTryclopsMP1::InAttackPosition(CStateManager& mgr, float p2) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed &&
      player.GetAttachedActor() == kInvalidUniqueId) {
    const CVector3f pos = player.GetTranslation();
    const CVector3f center =
        player.GetTranslation() + CVector3f(-0.f, player.GetMorphBall()->GetBallRadius(), 0.f);
    const CAABox bounds = player.GetBoundingBox();
    if (GetStateMachineTime() < 0.2f) {
      static const float skMinFacing = acosf(CRelAngle::FromDegrees(25.f).AsRadians());
      const CVector2f delta(pos.GetX() - GetTranslation().GetX(),
                            pos.GetZ() - GetTranslation().GetZ());
      if (delta.IsNormalizable()) {
        const CVector2f dir = delta.AsNormalized();
        if (dir.GetX() * GetTransform().GetColumn(2).GetX() +
                dir.GetY() * GetTransform().GetColumn(2).GetZ() <
            skMinFacing) {
          return false;
        }
      }
    }
    return ObjectInVortexArea(pos, center, bounds, mgr);
  }
  return false;
}

bool CTryclopsMP1::InRange(CStateManager& mgr, float p2) {
  if (mBombId != kInvalidUniqueId) {
    if (const CBombMP1* bomb =
            TCastToConstPtr< CBombMP1 >(GameLogicMP1(mgr).GetObjectById(mBombId))) {
      const CVector3f pos = bomb->GetTranslation();
      return ObjectInVortexArea(pos, pos, *bomb->GetTouchBounds(), mgr);
    }
  }
  return false;
}

bool CTryclopsMP1::ObjectInVortexArea(const CVector3f& pos, const CVector3f& center,
                                      const CAABox& bounds, const CStateManager& mgr) {
  const CAABox ownBounds = GetBoundingBox();
  if (bounds.DoBoundsOverlap(ownBounds)) {
    return true;
  }
  const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
  const CVector3f forward = GetTransform().GetColumn(2);
  const CVector3f delta = center - (xf.GetTranslation() - 1.f * forward);
  const CVector3f angleDelta = pos - (xf.GetTranslation() - 4.f * forward);
  const float projection = CVector3f::Dot(delta.AsNormalized(), forward);
  const float angleProjection = CVector3f::Dot(angleDelta.AsNormalized(), forward);
  const float distance = delta.Magnitude();
  if (distance > 2.f) {
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        xf.GetTranslation(), (1.f / distance) * delta,
        distance - GameLogicMP1(mgr).GetPlayer()->GetMorphBall()->GetBallRadius(), skVortexFilter);
    if (result.IsValid()) {
      return false;
    }
  }
  if (distance < mSuckRange) {
    return projection > 0.f && angleProjection > mMinSuckAngleProj;
  }
  return false;
}

bool CTryclopsMP1::TargetCaught(const CVector3f& pos, float range) {
  const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
  const CVector3f delta = pos - xf.GetTranslation();
  return delta.MagSquared() <= range;
}

bool CTryclopsMP1::Inside(CStateManager& mgr, float arg) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (player.GetAttachedActor() != kInvalidUniqueId) {
    return false;
  }
  const CTransform4f& xf = player.GetTransform();
  const CVector3f pos =
      xf.GetTranslation() + CVector3f(-0.f, player.GetMorphBall()->GetBallRadius(), 0.f);
  mPlayerRotation = xf.GetRotation();
  return TargetCaught(pos, arg);
}

bool CTryclopsMP1::InPosition(CStateManager& mgr, float arg) {
  if (mBombId != kInvalidUniqueId) {
    if (const CBombMP1* bomb =
            TCastToConstPtr< CBombMP1 >(GameLogicMP1(mgr).GetObjectById(mBombId))) {
      return TargetCaught(bomb->GetTranslation(), arg);
    }
  }
  return false;
}

bool CTryclopsMP1::HearShot(CStateManager& mgr, float p2) {
  mVulnerable = false;
  if (mBombId != kInvalidUniqueId) {
    if (TCastToConstPtr< CBombMP1 >(GameLogicMP1(mgr).GetObjectById(mBombId))) {
      mVulnerable = true;
      return false;
    }
    mBombId = kInvalidUniqueId;
    return true;
  }
  return true;
}

void CTryclopsMP1::Suck(CStateManager& mgr, EStateMsg msg, float dt) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  switch (msg) {
  case kStateMsg_Activate:
    player.EnableLeaveMorphBall(false);
    player.MorphBall()->DisableHalfPipeStatus();
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal6);
    break;
  case kStateMsg_Update:
    if (player.GetAttachedActor() == kInvalidUniqueId) {
      AttractPlayer(mgr, dt);
    }
    break;
  case kStateMsg_Deactivate:
    player.EnableLeaveMorphBall(true);
    player.AddMaterial(kMT_Solid, mgr);
    break;
  }
}

void CTryclopsMP1::SelectTarget(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Activate: {
    CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    player.EnableLeaveMorphBall(true);
    player.AddMaterial(kMT_Solid, mgr);
    mTargetingBomb = true;
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal6);
    break;
  }
  case kStateMsg_Update:
    AttractBomb(mgr, dt);
    break;
  }
}

void CTryclopsMP1::AttractPlayer(CStateManager& mgr, float dt) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
  const CVector3f delta = player.GetTranslation() - xf.GetTranslation();
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    const float distance = delta.Magnitude();
    if (distance < 3.f) {
      player.Stop(mgr);
      CenterPlayer(mgr, xf.GetTranslation(), dt);
    } else {
      const float force = mSuckForceMultiplier * (mSuckRange / (distance * distance));
      const CVector3f massDirection = player.GetMass(mgr) * -delta;
      const CVector3f forceVector = force * massDirection;
      player.ApplyForceWR(mgr, forceVector, CAxisAngle::ZeroRotation());
    }
  }
}

void CTryclopsMP1::AttractBomb(CStateManager& mgr, float dt) {
  if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
    const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
    const CVector3f target = xf.GetTranslation() + kBombPosOffset;
    const CVector3f position = bomb->GetTranslation();
    const CVector3f direction = (target - position).AsNormalized();
    bomb->SetVelocityWR((1.f / (2.f * dt)) * direction);
  }
}

void CTryclopsMP1::CenterPlayer(CStateManager& mgr, const CVector3f& pos, float dt) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f center =
      player.GetTranslation() + CVector3f(-0.f, player.GetMorphBall()->GetBallRadius(), 0.f);
  const CVector3f direction = (pos - center).AsNormalized();
  const CVector3f velocity = (1.f / (2.f * dt)) * direction;
  player.SetVelocityWR(mgr, velocity);
}

void CTryclopsMP1::Crouch(CStateManager& mgr, EStateMsg msg, float p3) {
  CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  switch (msg) {
  case kStateMsg_Activate: {
    const TUniqueId waypointId = GetConnectedObject(mgr, kSS_Retreat, kSM_Follow);
    if (const CActorMP1* waypoint =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(waypointId))) {
      SetDestPos(waypoint->GetTranslation());
    }
    CPlayerMP1& currentPlayer = *GameLogicMP1(mgr).GetPlayer();
    currentPlayer.Stop(mgr);
    currentPlayer.RemoveMaterial(kMT_Solid, mgr);
    SendScriptMsgs(kSS_Inside, mgr, kSM_None);
    GameLogicMP1(mgr).GetPlayer()->AttachActorToPlayer(GetUniqueId(), true);
    player->EnableLeaveMorphBall(false);
    player->MorphBall()->DisableHalfPipeStatus();
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    break;
  }
  case kStateMsg_Update: {
    const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
    SetPlayerPosition(mgr, xf.GetTranslation());
    break;
  }
  case kStateMsg_Deactivate: {
    if (player->GetAttachedActor() == GetUniqueId()) {
      player->DetachActorFromPlayer();
    }
    CPlayerMP1& currentPlayer = *GameLogicMP1(mgr).GetPlayer();
    currentPlayer.EnableLeaveMorphBall(true);
    currentPlayer.AddMaterial(kMT_Solid, mgr);
    break;
  }
  }
}

void CTryclopsMP1::JumpBack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Activate: {
    const TUniqueId waypointId = GetConnectedObject(mgr, kSS_Retreat, kSM_Follow);
    if (const CActorMP1* waypoint =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(waypointId))) {
      SetDestPos(waypoint->GetTranslation());
    }
    if (mBombId != kInvalidUniqueId) {
      if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
        bomb->SetFuseDisabled(false);
      } else {
        mBombId = kInvalidUniqueId;
      }
    }
    SendScriptMsgs(kSS_Inside, mgr, kSM_None);
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    break;
  }
  case kStateMsg_Update:
    SetBombPosition(mgr);
    break;
  }
}

void CTryclopsMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::PathFind(mgr, msg, dt);
  const CVector3f forward = GetTransform().GetColumn(2);
  const CVector3f move = GetBodyCtrl()->GetCommandMgr().GetMoveVector();
  if (CVector3f::Dot(forward, move) < 0.f && move.IsNormalizable()) {
    BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(CVector3f::skZeroVector, move.AsNormalized(), 1.f));
  }
  ApplySeparationBehavior(mgr);
}

void CTryclopsMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float dt) { PathFind(mgr, msg, dt); }

void CTryclopsMP1::Approach(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::PathFind(mgr, msg, dt);
  ApplySeparationBehavior(mgr);
  switch (msg) {
  case kStateMsg_Activate:
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Update:
    SetBombPosition(mgr);
    break;
  }
}

void CTryclopsMP1::PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::PathFind(mgr, msg, dt);
  ApplySeparationBehavior(mgr);
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  switch (msg) {
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Activate:
    player.Stop(mgr);
    player.RemoveMaterial(kMT_Solid, mgr);
    player.EnableLeaveMorphBall(false);
    player.MorphBall()->DisableHalfPipeStatus();
    GameLogicMP1(mgr).GetPlayer()->AttachActorToPlayer(GetUniqueId(), true);
    break;
  case kStateMsg_Update: {
    const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
    SetPlayerPosition(mgr, xf.GetTranslation());
    break;
  }
  }
}

void CTryclopsMP1::SetPlayerPosition(CStateManager& mgr, const CVector3f& p2) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  player.Stop(mgr);
  player.RemoveMaterial(kMT_Solid, mgr);
  CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr)) * mPlayerRotation;
  xf.AddTranslation(CVector3f(-0.f, -0.5f, 0.f));
  player.SetTransform(xf);
  if (!mBallCloseToCollision) {
    mPlayerTransform = xf;
  }
}

void CTryclopsMP1::SetBombPosition(CStateManager& mgr) {
  if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
    CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
    xf.AddTranslation(kBombPosOffset);
    bomb->SetTransform(xf);
  }
}

void CTryclopsMP1::Attack(CStateManager& mgr, EStateMsg msg, float p3) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  switch (msg) {
  case kStateMsg_Activate:
    player.Stop(mgr);
    player.RemoveMaterial(kMT_Solid, mgr);
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(false);
    mAnimState = kAS_Ready;
    mShotTarget = false;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 1);
    if (!mShotTarget) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
      SetPlayerPosition(mgr, xf.GetTranslation());
    }
    break;
  case kStateMsg_Deactivate: {
    mAnimState = kAS_NotReady;
    if (GameLogicMP1(mgr).GetPlayer()->GetAttachedActor() == GetUniqueId()) {
      player.DetachActorFromPlayer();
    }
    CPlayerMP1& currentPlayer = *GameLogicMP1(mgr).GetPlayer();
    currentPlayer.EnableLeaveMorphBall(true);
    currentPlayer.AddMaterial(kMT_Solid, mgr);
    break;
  }
  }
}

void CTryclopsMP1::GetUp(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mShotTarget = false;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 1);
    if (!mShotTarget) {
      SetBombPosition(mgr);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CTryclopsMP1::ShootPlayer(CStateManager& mgr, const CTransform4f& xf, float speed) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f direction = xf.GetColumn(2).AsNormalized();
  player.EnableLeaveMorphBall(true);
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    mShotTarget = true;
    mIgnoreMorphballTimer = 1.5f;
    player.Stop(mgr);
    CTransform4f playerXf = xf * mPlayerRotation;
    playerXf.AddTranslation(CVector3f(-0.f, -0.5f, 0.f));
    player.Teleport(playerXf, mgr, false);
    player.ApplyImpulseWR(mgr, speed * (player.GetMass(mgr) * direction),
                          CAxisAngle::ZeroRotation());
    player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    player.AddMaterial(kMT_Solid, mgr);
    GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player.GetUniqueId(), GetUniqueId(),
                                  GetContactDamage(),
                                  NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
  }
}

void CTryclopsMP1::ShootBomb(CStateManager& mgr, const CTransform4f& xf) {
  if (mBombId != kInvalidUniqueId) {
    const CVector3f direction = xf.GetColumn(2).AsNormalized();
    if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
      bomb->SetVelocityWR((Area()->Random().Float() * 5.f + 20.f) * direction);
      bomb->SetConstantAccelerationWR(CVector3f(-0.f, -24.525002f, 0.f));
    }
  }
  mVulnerable = false;
  mShotTarget = true;
  mBombId = kInvalidUniqueId;
}

bool CTryclopsMP1::SpotPlayer(CStateManager& mgr, float p2) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (mBombId != kInvalidUniqueId) {
    if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
      if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
        const CVector3f playerDelta = player.GetTranslation() - GetTranslation();
        const CVector3f bombDelta = bomb->GetTranslation() - GetTranslation();
        const bool closer = playerDelta.MagSquared() < bombDelta.MagSquared();
        if (closer) {
          if (!bomb->IsDetonated()) {
            bomb->SetFuseDisabled(false);
            bomb->SetIsBeingDragged(false);
          }
          mBombId = kInvalidUniqueId;
        }
        return closer;
      }
    }
  }
  return true;
}

void CTryclopsMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float p3) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  switch (msg) {
  case kStateMsg_Activate: {
    if (mBombId == kInvalidUniqueId) {
      CPlayerMP1& activePlayer = *GameLogicMP1(mgr).GetPlayer();
      activePlayer.Stop(mgr);
      activePlayer.RemoveMaterial(kMT_Solid, mgr);
      GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(false);
    }
    TUniqueId waypointId = GetConnectedObject(mgr, kSS_Modify, kSM_Follow);
    bool retreat = false;
    if (waypointId == kInvalidUniqueId) {
      waypointId = GetConnectedObject(mgr, kSS_Retreat, kSM_Follow);
      retreat = true;
    }
    if (const CActorMP1* waypoint =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(waypointId))) {
      CVector3f direction = retreat ? waypoint->GetTransform().GetColumn(2)
                                    : waypoint->GetTranslation() - GetTranslation();
      CVector3f forward = GetTransform().GetColumn(2);
      forward.SetY(0.f);
      direction.Normalize();
      direction.SetY(0.f);
      SetDestPos(GetTranslation() + direction);
      if (__builtin_fabsf(CVector3f::Dot(forward, direction)) < 0.9998f) {
        mAnimState = kAS_Ready;
      }
    }
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Turn, &CPatternedMP1::TryTurn, 0);
    if (mBombId == kInvalidUniqueId) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
      SetPlayerPosition(mgr, xf.GetTranslation());
    } else {
      SetBombPosition(mgr);
    }
    break;
  case kStateMsg_Deactivate: {
    mAnimState = kAS_NotReady;
    CPlayerMP1& currentPlayer = *GameLogicMP1(mgr).GetPlayer();
    currentPlayer.EnableLeaveMorphBall(true);
    currentPlayer.AddMaterial(kMT_Solid, mgr);
    if (GameLogicMP1(mgr).GetPlayer()->GetAttachedActor() == GetUniqueId()) {
      player.DetachActorFromPlayer();
    }
    break;
  }
  }
}

void CTryclopsMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                   EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile:
    if (mBombId == kInvalidUniqueId) {
      ShootPlayer(mgr, GetLctrTransform(node), mDizzy ? 5.f : mLaunchSpeed);
    } else {
      ShootBomb(mgr, GetLctrTransform(node));
    }
    handled = true;
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

const CDamageVulnerabilityMP1* CTryclopsMP1::GetDamageVulnerability() const {
  if (mVulnerable) {
    return CAiMP1::GetDamageVulnerability();
  }
  return &skPowerBombVulnerability;
}

const CDamageVulnerabilityMP1*
CTryclopsMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& p2, const CVector3f& p3,
                                     const CDamageInfoMP1& p4) const {
  if (mVulnerable && mBombId == p1) {
    return CAiMP1::GetDamageVulnerability();
  }
  return &skPowerBombVulnerability;
}

void CTryclopsMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (mAlive) {
    if (player.GetAttachedActor() == GetUniqueId()) {
      player.EnableLeaveMorphBall(true);
      player.AddMaterial(kMT_Solid, mgr);
      player.SetTransform(mPlayerTransform);
      player.DetachActorFromPlayer();
    } else if (mBombId != kInvalidUniqueId) {
      if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
        if (!bomb->IsDetonated()) {
          bomb->SetFuseDisabled(false);
          bomb->SetIsBeingDragged(false);
        }
      }
      mBombId = kInvalidUniqueId;
    }
  }
  CPatternedMP1::Death(mgr, direction, state);
}

void CTryclopsMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  }
  CPatternedMP1::TargetPatrol(mgr, msg, dt);
}

void CTryclopsMP1::Cover(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    if (!mTargetingBomb) {
      mIgnoreMorphballTimer = 1.5f;
    }
    CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    if (player.GetAttachedActor() == GetUniqueId()) {
      player.EnableLeaveMorphBall(true);
      player.AddMaterial(kMT_Solid, mgr);
      player.DetachActorFromPlayer();
    }
    break;
  }
}

bool CTryclopsMP1::CoverBlown(CStateManager& mgr, float p2) {
  switch (mPathFindSearch.OnPath(GetTranslation())) {
  case CPathFindSearchMP1::kR_InvalidArea:
    return false;
  default:
    return true;
  }
}

bool CTryclopsMP1::IsDizzy(CStateManager& mgr, float p2) { return mDizzy; }

bool CTryclopsMP1::ShouldRetreat(CStateManager& mgr, float p2) {
  const TUniqueId waypointId = GetConnectedObject(mgr, kSS_Modify, kSM_Next);
  if (const CActorMP1* waypoint =
          TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(waypointId))) {
    SetDestPos(waypoint->GetTranslation());
    return true;
  }
  return false;
}

void CTryclopsMP1::ApplySeparationBehavior(CStateManager& mgr) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
      if (ai != this && ai->GetAreaId() == GetAreaId()) {
        const CVector3f separation =
            mSteeringBehaviors.Separation(*this, ai->GetTranslation(), 8.f);
        if (separation.IsNonZero()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(separation, CVector3f::skZeroVector, 1.f));
        }
      }
    }
  }
}

void CTryclopsMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::Patrol(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  case kStateMsg_Update:
    ApplySeparationBehavior(mgr);
    break;
  }
}

void CTryclopsMP1::TargetPlayer(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::TargetPlayer(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate:
    if (mBombId != kInvalidUniqueId) {
      if (CBombMP1* bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(mBombId))) {
        if (!bomb->IsDetonated()) {
          bomb->SetFuseDisabled(false);
          bomb->SetIsBeingDragged(false);
        }
        mBombId = kInvalidUniqueId;
      }
    }
    break;
  }
}

void CTryclopsMP1::Dizzy(CStateManager& mgr, EStateMsg msg, float p3) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  switch (msg) {
  case kStateMsg_Activate:
    player.Stop(mgr);
    player.RemoveMaterial(kMT_Solid, mgr);
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(false);
    mAnimState = kAS_Ready;
    mShotTarget = false;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 0);
    if (!mShotTarget) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l(kMouthLctr));
      SetPlayerPosition(mgr, xf.GetTranslation());
    }
    break;
  case kStateMsg_Deactivate: {
    mAnimState = kAS_NotReady;
    CPlayerMP1& currentPlayer = *GameLogicMP1(mgr).GetPlayer();
    if (currentPlayer.GetAttachedActor() == GetUniqueId()) {
      currentPlayer.EnableLeaveMorphBall(true);
      currentPlayer.AddMaterial(kMT_Solid, mgr);
      player.DetachActorFromPlayer();
      mDizzy = false;
    }
    break;
  }
  }
}

bool CTryclopsMP1::BallCloseToCollision(const CStateManager& mgr) const {
  const CVector3f rayStart = GetLctrTransform(rstl::string_l(skLockOnLctr)).GetTranslation();
  const CRayCastResultMP1 ray = GameLogicMP1(mgr).RayStaticIntersection(
      rayStart, GetTransform().GetColumn(2), 3.f, skAnyFilter);
  if (ray.IsValid()) {
    return true;
  }
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const float radius = player.GetMorphBall()->GetBallRadius();
  const CCollidableSphere sphere(
      kInvalidUniqueId,
      NGamePhysicsUtilsMP1::TranslateMP1Material(CMaterialListMP1(kMT_Player, kMT_Solid)),
      CSphere(player.GetTranslation() + CVector3f(-0.f, radius, 0.f), radius),
      CCollidableSphere::kTB_Unknown0);
  return NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), sphere,
                                                          CTransform4f::skIdentity, skBallFilter);
}

CPathFindSearchAdapterMP1* CTryclopsMP1::GetSearchPath() { return &mPathFindSearch; }

bool CTryclopsMP1::IsListening() const { return true; }
