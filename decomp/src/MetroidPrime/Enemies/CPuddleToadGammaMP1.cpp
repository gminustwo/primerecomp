#include "MetroidPrime/Enemies/CPuddleToadGammaMP1.hpp"

#include "Collision/CCollidableOBBoxTree.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionPrimitiveMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CPhysicsStateMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CBombMP1.hpp"
#include "libm.h"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

const CVector3f CPuddleToadGammaMP1::skBellyOffset(-0.f, -0.3f, 0.1f);
const char* CPuddleToadGammaMP1::mMouthLocatorName = "MOUTH_LCTR_SDK";
const char* CPuddleToadGammaMP1::mBellyLocatorName = "SAMUS_POS_LCTR_SDK";

static const CIncludeExcludeCollisionFilterMP1 skSolidFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_Character, kMT_Player, kMT_ProjectilePassthrough)));

CPuddleToadGammaMP1::CPuddleToadGammaMP1(
    const CEntityInfoMP1& info, CPatternedMP1::EFlavorType flavor, const CTransform4f& xf,
    const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo, const CActorParametersMP1& aParms,
    float suckForceMultiplier, float suckAngle, float playerSuckRange, CVector3f localShootDir,
    float playerShootSpeed, float shouldAttackWaitTime, float spotPlayerWaitTime,
    const CDamageInfoMP1& playerShootDamage, const CDamageInfoMP1& dInfo2,
    CObjectId collisionTreeId)
: CPatternedMP1(kPA_PuddleToadGamma, flavor, info, xf, mData, pInfo, kMT_Flyer, kCT_Zero,
                CBodyStateInfoMP1::kBT_Restricted, aParms, CKnockBackMgrMP1::kCS_Large)
, mStateProg(0)
, mWaitTimer(0.f)
, mPlayerShootDamage(playerShootDamage)
, mDInfo2(dInfo2)
, mSuckForceMultiplier(suckForceMultiplier)
, mMinSuckAngleProj(cosf(suckAngle * 0.5f * 0.017453292f))
, mPlayerSuckRange(playerSuckRange)
, mLocalShootDir(localShootDir)
, mPlayerShootSpeed(playerShootSpeed)
, mShouldAttackWaitTime(shouldAttackWaitTime)
, mSpotPlayerWaitTime(spotPlayerWaitTime)
, mSuckPoint(CVector3f::skZeroVector)
, mDamageablePoint(CVector3f::skZeroVector)
, mCollisionTree(TOptionalToken< COBBoxCollisionTree >::GetObjLocked(
      *gpResourceStore, collisionTreeId, info.GetOwner()->EntityGOC()->GetAreaAssetId()))
, mPlayerInside(false)
, mWaitTimerActive(false)
, mShotPlayer(false) {
  mDisableMove = true;
  KnockBackCtrl().SetEnableBurn(false);
  KnockBackCtrl().SetEnableLaggedBurnDeath(false);
  KnockBackCtrl().SetEnableShock(false);
  KnockBackCtrl().SetEnableFreeze(false);
  KnockBackCtrl().Set_x81_7(false);
}

void CPuddleToadGammaMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  if (mWaitTimerActive) {
    mWaitTimer += dt;
  }
}

bool CPuddleToadGammaMP1::PlayerInVortexArea(const CStateManager& mgr) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CTransform4f xf = GetLctrTransform(rstl::string_l(mMouthLocatorName));
  const CVector3f playerCenter =
      player.GetTranslation() + CVector3f(-0.f, player.GetMorphBall()->GetBallRadius(), 0.f);
  const CVector3f forward = GetTransform().Rotate(CVector3f(-0.f, 0.f, 1.f));
  const CVector3f delta = playerCenter - (xf.GetTranslation() - 1.f * forward);
  const CVector3f angleDelta = player.GetTranslation() - (xf.GetTranslation() - 4.f * forward);
  const float projection = CVector3f::Dot(delta.AsNormalized(), forward);
  const float angleProjection = CVector3f::Dot(angleDelta.AsNormalized(), forward);
  const float distance = delta.Magnitude();
  if (distance > 2.f) {
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        xf.GetTranslation(), (1.f / distance) * delta,
        distance - player.GetMorphBall()->GetBallRadius(), skSolidFilter);
    if (result.IsValid()) {
      return false;
    }
  }
  return projection > 0.f && distance < mPlayerSuckRange && angleProjection > mMinSuckAngleProj;
}

void CPuddleToadGammaMP1::SuckPlayer(CStateManager& mgr, float arg) {
  CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f playerPos = player->GetTranslation();
  const CVector3f posDiff = playerPos - mSuckPoint;
  if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    const float mag = posDiff.Magnitude();
    if (mag < 3.f) {
      player->Stop(mgr);
      CenterPlayer(mgr, mSuckPoint, arg);
    } else {
      const float force = mSuckForceMultiplier * (mPlayerSuckRange / (mag * mag));
      const CVector3f forceVec = force * (player->GetMass(mgr) * -posDiff);
      player->ApplyForceWR(mgr, forceVec, CAxisAngle::ZeroRotation());
    }
  }
}

const CDamageVulnerabilityMP1* CPuddleToadGammaMP1::GetDamageVulnerability() const {
  return &CDamageVulnerabilityMP1::sImmuneVulnerability;
}

const CDamageVulnerabilityMP1*
CPuddleToadGammaMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& pos, const CVector3f& p3,
                                            const CDamageInfoMP1& p4) const {
  if (mPlayerInside && (mDamageablePoint - pos).MagSquared() < 4.f) {
    return CAiMP1::GetDamageVulnerability();
  }
  return &CDamageVulnerabilityMP1::sImmuneVulnerability;
}

void CPuddleToadGammaMP1::ShootPlayer(CStateManager& mgr, float speed) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f shootDir = GetTransform().Rotate(mLocalShootDir.AsNormalized());
  player.EnableLeaveMorphBall(true);
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    mShotPlayer = true;
    player.Stop(mgr);
    player.SetVelocityWR(mgr, CVector3f::skZeroVector);
    player.ApplyImpulseWR(mgr, speed * (player.GetMass(mgr) * shootDir),
                          CAxisAngle::ZeroRotation());
    player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(),
                                  GetUniqueId(), mPlayerShootDamage,
                                  NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
    player.MorphBall()->SetAsProjectile();
    TEntityList nearList;
    GameLogicMP1(mgr).BuildNearList(nearList, GetBoundingBox(),
                                    CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Bomb)),
                                    this);
    for (auto it = (nearList.begin()); it != nearList.end(); it++) {
      if (CBombMP1* const bomb = TCastToPtr< CBombMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
        bomb->SetVelocityWR((Area()->Random().Float() * 5.f + 20.f) * shootDir);
        bomb->SetConstantAccelerationWR(CVector3f(-0.f, -kGravityAccel, 0.f));
      }
    }
  }
}

void CPuddleToadGammaMP1::SetSolid(CStateManager& mgr, bool solid) {
  if (solid) {
    AddMaterial(kMT_Solid, mgr);
    RemoveMaterial(kMT_NonSolidDamageable, mgr);
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Remove(kMT_Player);
    SetMaterialFilter(mgr, filter);
  } else {
    RemoveMaterial(kMT_Solid, mgr);
    AddMaterial(kMT_NonSolidDamageable, mgr);
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Add(kMT_Player);
    SetMaterialFilter(mgr, filter);
  }
}

void CPuddleToadGammaMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                          EUserEventType type, float dt) {
  switch (type) {
  case kUE_Projectile:
    ShootPlayer(mgr, mPlayerShootSpeed);
    break;
  default:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}

void CPuddleToadGammaMP1::PositionCamera(CStateManager& mgr) {
  SendScriptMsgs(kSS_Inside, mgr, kSM_None);
}

void CPuddleToadGammaMP1::CenterPlayer(CStateManager& mgr, const CVector3f& pos, float dt) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f direction = (pos - player.GetTranslation()).AsNormalized();
  const CVector3f velocity = (1.f / (2.f * dt)) * direction;
  player.SetVelocityWR(mgr, velocity);
}

void* CPuddleToadGammaMP1::TypesMatch(int type) const {
  if (type == kTI_CPuddleToadGammaMP1) {
    return const_cast< CPuddleToadGammaMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CPuddleToadGammaMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                          CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered: {
    if (mCollisionTree.valid()) {
      SetCollisionObject(mgr, rstl::ncrc_ptr< CCollidableObject >(
                                  CCollidableOBBoxTree::BuildCollidableOBBoxTree(
                                      GetOwnerGOC()->GetUniqueId(), *mCollisionTree)
                                      .release()));
    }
    BodyCtrl()->Activate(mgr);
    const CTransform4f xf = GetLctrTransform(rstl::string_l(mBellyLocatorName));
    mSuckPoint = xf.GetTranslation() + GetTransform().Rotate(skBellyOffset);
    mDamageablePoint = mSuckPoint;
    RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
    AddMaterial(kMT_Immovable, mgr);
    AddMaterial(kMT_SolidCharacter, mgr);
    break;
  }
  default:
    break;
  }
}

void CPuddleToadGammaMP1::SetPlayerPosition(CStateManager& mgr, const CVector3f& pos) {
  const float dt = mPreThinkDt;
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  player.Stop(mgr);
  player.SetVelocityWR(mgr, CVector3f::skZeroVector);
  const bool hadSolid = GetMaterialList().HasMaterial(kMT_Solid);
  if (hadSolid) {
    RemoveMaterial(kMT_Solid, mgr);
  }
  CPhysicsStateMP1 state = player.GetPhysicsState(mgr);
  player.Stop(mgr);
  player.MoveToWR(mgr, pos, dt);
  NCollisionMP1::UnsafeMove(mgr, player, dt, nullptr);
  state.SetTranslation(player.GetTranslation());
  player.SetPhysicsState(mgr, state);
  if (hadSolid) {
    AddMaterial(kMT_Solid, mgr);
  }
}

bool CPuddleToadGammaMP1::InAttackPosition(CStateManager& mgr, float p2) {
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    return PlayerInVortexArea(mgr);
  }
  return false;
}

bool CPuddleToadGammaMP1::Inside(CStateManager& mgr, float p2) {
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - mSuckPoint;
    if (CVector3f::Dot(delta, GetTransform().GetColumn(2)) <= 0.f && delta.MagSquared() < 2.f) {
      return true;
    }
  }
  return false;
}

bool CPuddleToadGammaMP1::ShouldAttack(CStateManager& mgr, float p2) {
  return mWaitTimer >= mShouldAttackWaitTime;
}

bool CPuddleToadGammaMP1::SpotPlayer(CStateManager& mgr, float p2) {
  return mWaitTimer >= mSpotPlayerWaitTime;
}

void CPuddleToadGammaMP1::InActive(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    SetSolid(mgr, true);
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(true);
    StateMachineState().SetDelay(2.f);
    break;
  }
}

void CPuddleToadGammaMP1::Active(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    const CTransform4f xf = GetLctrTransform(rstl::string_l(mBellyLocatorName));
    mSuckPoint = xf.GetTranslation() + GetTransform().Rotate(skBellyOffset);
    mWaitTimer = 0.f;
    mWaitTimerActive = true;
    SetSolid(mgr, true);
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(true);
    break;
  }
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    mWaitTimerActive = false;
    break;
  }
}

void CPuddleToadGammaMP1::Suck(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    SetSolid(mgr, false);
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(false);
    GameLogicMP1(mgr).GetPlayer()->MorphBall()->DisableHalfPipeStatus();
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_LoopReaction) {
        mStateProg = 1;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopReactionCmdMP1(pas::kRT_Zero));
      }
      break;
    case 1:
      SuckPlayer(mgr, dt);
      break;
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    break;
  }
}

bool CPuddleToadGammaMP1::LostInterest(CStateManager& mgr, float p2) {
  return !GetTouchBounds()->DoBoundsOverlap(GameLogicMP1(mgr).GetPlayer()->GetBoundingBox());
}

void CPuddleToadGammaMP1::Crouch(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    mWaitTimer = 0.f;
    mWaitTimerActive = true;
    mPlayerInside = true;
    GameLogicMP1(mgr).GetPlayer()->Stop(mgr);
    GameLogicMP1(mgr).GetPlayer()->SetVelocityWR(mgr, CVector3f::skZeroVector);
    PositionCamera(mgr);
    if (!GameLogicMP1(mgr).GetPlayer()->AttachActorToPlayer(GetUniqueId(), false)) {
      mWaitTimer = 100.f;
    }
    SetSolid(mgr, false);
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(false);
    GameLogicMP1(mgr).GetPlayer()->MorphBall()->DisableHalfPipeStatus();
    SetSolid(mgr, false);
    break;
  case kStateMsg_Update: {
    const CTransform4f xf = GetLctrTransform(rstl::string_l(mBellyLocatorName));
    mSuckPoint = xf.GetTranslation() + GetTransform().Rotate(skBellyOffset);
    SetPlayerPosition(mgr, mSuckPoint);
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Locomotion) {
        mStateProg = 1;
      } else {
        BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
      }
      break;
    case 1:
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    if (GameLogicMP1(mgr).GetPlayer()->GetAttachedActor() == GetUniqueId()) {
      GameLogicMP1(mgr).GetPlayer()->DetachActorFromPlayer();
    }
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(true);
    mWaitTimerActive = false;
    break;
  }
}

void CPuddleToadGammaMP1::Attack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    GameLogicMP1(mgr).GetPlayer()->Stop(mgr);
    GameLogicMP1(mgr).GetPlayer()->SetVelocityWR(mgr, CVector3f::skZeroVector);
    BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_One));
    mShotPlayer = false;
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(false);
    GameLogicMP1(mgr).GetPlayer()->MorphBall()->SetBombJumpState(
        CMorphBallMP1::kBJS_BombJumpDisabled);
    break;
  case kStateMsg_Update:
    if (!mShotPlayer) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l(mBellyLocatorName));
      mSuckPoint = xf.GetTranslation() + GetTransform().Rotate(skBellyOffset);
      SetPlayerPosition(mgr, mSuckPoint);
    } else if (LostInterest(mgr, 0.f)) {
      SetSolid(mgr, true);
    }
    break;
  case kStateMsg_Deactivate:
    SetSolid(mgr, true);
    GameLogicMP1(mgr).GetPlayer()->EnableLeaveMorphBall(true);
    GameLogicMP1(mgr).GetPlayer()->MorphBall()->SetBombJumpState(
        CMorphBallMP1::kBJS_BombJumpAvailable);
    mPlayerInside = false;
    break;
  }
}

rstl::optional_object< CAABox > CPuddleToadGammaMP1::GetTouchBounds() const {
  if (GetActive()) {
    if (mCollisionTree.valid()) {
      return GetCollisionPrimitive()->GetTransformedAABox(GetTransform());
    }
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

CTransform4f CPuddleToadGammaMP1::GetPrimitiveTransform() const {
  CTransform4f xf = GetTransform();
  xf.AddTranslation(GetPrimitiveOffset());
  return xf;
}

CPuddleToadGammaMP1::~CPuddleToadGammaMP1() {}
