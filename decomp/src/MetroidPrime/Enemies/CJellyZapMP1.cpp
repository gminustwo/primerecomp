#include "MetroidPrime/Enemies/CJellyZapMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CFishCloudMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"

CJellyZapMP1::CJellyZapMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                           const CModelDataMP1& mData, const CDamageInfoMP1& attackDamage,
                           float attackRadius, float suitPull, float morphedPull,
                           float gravitySuitPull, float attackDelay, float attackTime,
                           float flinchTime, float driftSpeed, float priority, float repulseRadius,
                           float attractRadius, float suckTime, bool drifts,
                           const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms)
: CPatternedMP1(kPA_JellyZap, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Medium)
, mShellOpen(0)
, mAttackDamage(attackDamage)
, mAttackRadius(attackRadius)
, mSuitPull(suitPull)
, mGravitySuitPull(gravitySuitPull)
, mMorphedPull(morphedPull)
, mDriftSpeed(driftSpeed)
, mPriority(priority)
, mRepulseRadius(repulseRadius)
, mAttractRadius(attractRadius)
, mAttackDelay(attackDelay)
, mAttackTime(attackTime)
, mFlinchTime(flinchTime)
, mSuckTime(suckTime)
, x854_0_(false)
, x854_1_(false)
, x854_2_(drifts) {
  SetPatternedHot(true);
  SetBaseDamageMag(0.05f);
}

void* CJellyZapMP1::TypesMatch(int type) const {
  if (type == kTI_CJellyZapMP1) {
    return const_cast< CJellyZapMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CJellyZapMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);

  if (!GetActive()) {
    return;
  }

  if (x854_0_) {
    BodyCtrl()->FaceDirection(
        mgr, GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation(), dt);
  }

  float damage = mBaseDamageMag;

  if (x854_1_ && GetBodyCtrl()->GetPercentageFrozen() == 0.f) {
    damage += dt / 0.3f;
  } else {
    damage -= dt / 0.75f;
  }

  SetBaseDamageMag(CMath::Clamp(0.f, damage, 1.f));
}

void CJellyZapMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);

  switch (msg) {
  case kSM_Activate:
    AddAttractor(mgr);
    break;
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    break;
  case kSM_Deleted:
  case kSM_Deactivate:
    RemoveAllAttractors(mgr);
    break;
  default:
    break;
  }
}

void CJellyZapMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                   EUserEventType type, float dt) {

  static CMaterialFilterMP1 playerFilter =
      CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player));
  bool skipCall = false;
  switch (type) {
  case kUE_DamageOn: {
    GameLogicMP1(mgr).ApplyDamageToWorld(mgr, GetUniqueId(), *this, GetTranslation(), mAttackDamage,
                                         playerFilter);
    skipCall = true;
  } break;
  default:
    break;
  }

  if (!skipCall) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

bool CJellyZapMP1::InDetectionRange(CStateManager& mgr, float arg) {
  if (GameLogicMP1(mgr).GetPlayer()->IsInFluid() != true) {
    return false;
  }
  return CPatternedMP1::InDetectionRange(mgr, arg);
}

bool CJellyZapMP1::InAttackPosition(CStateManager& mgr, float arg) {
  if (GameLogicMP1(mgr).GetPlayer()->IsInFluid() != true) {
    return false;
  }

  return (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
         mAttackRadius * mAttackRadius;
}

bool CJellyZapMP1::ShouldSpecialAttack(CStateManager& mgr, float arg) {
  return ClosestToPlayer(mgr);
}

bool CJellyZapMP1::ShouldAttack(CStateManager& mgr, float arg) {
  return GetStateMachineTime() > mAttackDelay;
}

void CJellyZapMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetWasHit(false);
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    AddAttractor(mgr);
    mShellOpen = 0;
    break;
  default:
    break;
  }
}

void CJellyZapMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    x854_0_ = true;
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mShellOpen = 0;
    StateMachineState().SetDelay(GetPlayerLeashTime());
  } break;
  case kStateMsg_Update: {
    const CVector3f target =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() + CVector3f(-0.f, 1.f, 0.f);
    BodyCtrl()->CommandMgr().DeliverTargetVector(target - GetTranslation());

    if (x854_2_) {
      const CVector3f tmpMove = arg * (mDriftSpeed * CVector3f(-0.f, 0.f, 1.f));
      const CVector3f moveToImpulse =
          GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(tmpMove), arg);

      ApplyImpulseOR(mgr, moveToImpulse, CAxisAngle::ZeroRotation());
    }
  } break;
  case kStateMsg_Deactivate:
    x854_0_ = false;
    break;
  }
}

void CJellyZapMP1::Suck(CStateManager& mgr, EStateMsg msg, float arg) {
  const CPlayerStateMP1::EPlayerSuit suit = GameLogicMP1(mgr).GetPlayerState()->GetCurrentSuitRaw();
  switch (msg) {
  case kStateMsg_Activate:
    SetAnimationState(kAS_Ready);
    RemoveAllAttractors(mgr);
    mShellOpen = 1;
    SetWasHit(false);
    x854_0_ = true;
    x854_1_ = true;
    StateMachineState().SetDelay(mSuckTime);
    break;
  case kStateMsg_Update: {
    TryCommand(mgr, pas::kAS_LoopReaction, &CPatternedMP1::TryLoopedReaction, 0);
    const CVector3f target =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() + CVector3f(-0.f, 1.f, 0.f);
    BodyCtrl()->CommandMgr().DeliverTargetVector(target - GetTranslation());
    CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    float intensity = 1.f;
    if (GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit)) {
      intensity = 0.1f;
    }
    const CVector3f posDiff = player.GetTranslation() - GetTranslation();
    const float magnitude = posDiff.Magnitude();
    const float massScale =
        5.f * (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed ? mMorphedPull
               : suit == CPlayerStateMP1::kPS_Gravity                          ? mGravitySuitPull
                                                                               : mSuitPull);
    const float strength = massScale * player.GetMass(mgr);
    const float inverseMagnitude = 1.f / magnitude;
    const CVector3f pullForce = strength * (intensity * (inverseMagnitude * -posDiff));
    player.ApplyImpulseWR(mgr, arg * pullForce, CAxisAngle::ZeroRotation());
    player.UseCollisionImpulses(mgr);
    player.SetAccelerationChangeTimer(2.f * arg);
    GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), 0.1f, 0.1f);
    break;
  }
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    GameLogicMP1(mgr).PlayerState()->StaticInterference().RemoveSource(GetUniqueId());
    SetAnimationState(kAS_NotReady);
    x854_0_ = false;
    x854_1_ = false;
    break;
  }
}

bool CJellyZapMP1::HitShell(const CVector3f& p1) const { return mShellOpen != 1; }

EWeaponCollisionResponseTypes CJellyZapMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                     const CVector3f& pos,
                                                                     const CVector3f& p3,
                                                                     const CWeaponModeMP1& p4,
                                                                     int p5) const {
  EWeaponCollisionResponseTypes ret = kWCR_Unknown40;
  if (HitShell(pos)) {
    ret = kWCR_Unknown104;
  }

  return ret;
}

const CDamageVulnerabilityMP1*
CJellyZapMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& pos, const CVector3f& dir,
                                     const CDamageInfoMP1& info) const {
  if (HitShell(pos)) {
    return &CDamageVulnerabilityMP1::sImmuneRicochetVulnerability;
  }

  return CAiMP1::GetDamageVulnerability();
}

void CJellyZapMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    SetAnimationState(kAS_Ready);
    AddRepulsor(mgr);
    x854_1_ = true;
    const float distance =
        (GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation()).Magnitude();
    if (distance < mAttackDamage.GetRadius()) {
      const float staticTimer = 3.f * (1.f - distance / mAttackDamage.GetRadius()) + 2.f;
      if (staticTimer > GameLogicMP1(mgr).GetPlayer()->GetStaticTimer()) {
        GameLogicMP1(mgr).GetPlayer()->SetHudDisable(staticTimer, 0.5f, 2.5f,
                                                     CPlayerMP1::EHudDisableType(0));
        GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(
            GameLogicMP1(mgr).GetPlayer()->GetOrbitTargetId(), CPlayerMP1::kOB_ActivateOrbitSource,
            mgr);
      }
      GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), 0.5f, 0.5f);
    }
    StateMachineState().SetDelay(mAttackTime);
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 1);
    break;
  case kStateMsg_Deactivate:
    RemoveAllAttractors(mgr);
    SetAnimationState(kAS_NotReady);
    x854_1_ = false;
    break;
  }
}

void CJellyZapMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetWasHit(false);
    SetAnimationState(kAS_Ready);
    StateMachineState().SetDelay(mFlinchTime);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_KnockBack, &CPatternedMP1::TryFlinch, 0);
    break;
  case kStateMsg_Deactivate:
    SetAnimationState(kAS_NotReady);
    break;
  }
}

void CJellyZapMP1::AddAttractor(CStateManager& mgr) {
  AddSelfToFishCloud(mgr, mRepulseRadius, mPriority, true);
  AddSelfToFishCloud(mgr, mAttractRadius, mPriority, false);
}

void CJellyZapMP1::RemoveAllAttractors(CStateManager& mgr) { RemoveSelfFromFishCloud(mgr); }

void CJellyZapMP1::AddRepulsor(CStateManager& mgr) {
  AddSelfToFishCloud(mgr, mRepulseRadius, mPriority, true);
}

void CJellyZapMP1::AddSelfToFishCloud(CStateManager& mgr, float radius, float priority,
                                      bool repulsor) {
  for (auto conn = (GetConnectionList().begin()); conn != GetConnectionList().end(); ++conn) {
    if (!IsMP1Connection(mgr, *conn, kSS_Modify, kSM_Follow, true)) {
      continue;
    }
    TUniqueId id = GameLogicMP1(mgr).GetIdForScript(conn->mTarget);
    if (id == kInvalidUniqueId) {
      continue;
    }

    CFishCloudMP1* fishCloud = TCastToPtr< CFishCloudMP1 >(GameLogicMP1(mgr).ObjectById(id));
    if (!fishCloud) {
      continue;
    }

    if (repulsor) {
      fishCloud->AddRepulsor(GetUniqueId(), false, radius, priority);
    } else {
      fishCloud->AddAttractor(GetUniqueId(), false, radius, priority);
    }
  }
}

void CJellyZapMP1::RemoveSelfFromFishCloud(CStateManager& mgr) {
  for (auto conn = (GetConnectionList().begin()); conn != GetConnectionList().end(); ++conn) {
    if (!IsMP1Connection(mgr, *conn, kSS_Modify, kSM_Follow, true)) {
      continue;
    }
    TUniqueId id = GameLogicMP1(mgr).GetIdForScript(conn->mTarget);
    if (id == kInvalidUniqueId) {
      continue;
    }

    CFishCloudMP1* fishCloud = TCastToPtr< CFishCloudMP1 >(GameLogicMP1(mgr).ObjectById(id));
    if (!fishCloud) {
      continue;
    }
    fishCloud->RemoveAttractor(GetUniqueId());
    fishCloud->RemoveRepulsor(GetUniqueId());
  }
}

bool CJellyZapMP1::ClosestToPlayer(CStateManager& mgr) const {
  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const float ourDistance = (playerPos - GetTranslation()).MagSquared();
  float closestDistance = ourDistance;
  for (TMP1ObjectIterator< TPhysicsActorMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_PhysicsActor));
       IMP1EntityBaseGOC* object = it.Next();) {
    CEntityMP1* entity = object->EntityMP1();
    const CJellyZapMP1* zap = TCastToPtr< CJellyZapMP1 >(entity);
    if (zap && zap->GetAreaId() == GetAreaId() && zap != this) {
      const float distance = (playerPos - zap->GetTranslation()).MagSquared();
      if (distance < closestDistance) {
        closestDistance = distance;
      }
      if (zap->x854_1_) {
        return false;
      }
    }
  }
  return close_enough(closestDistance, ourDistance);
}

void CJellyZapMP1::KnockBack(const CVector3f& pos, CStateManager& mgr, const CDamageInfoMP1& info,
                             float magnitude, bool direct, bool inDeferred) {
  if (info.GetWeaponMode().GetType() == kWT_Ice) {
    const CVector3f newPos(0.f, 0.f, 0.f);
    const CUnitVector3f dir(GetTransform().TransposeRotate(pos));
    Freeze(mgr, newPos, dir, GetFreezeDuration());
  }
}
