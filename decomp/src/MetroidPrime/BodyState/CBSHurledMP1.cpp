#include "MetroidPrime/BodyState/CBSHurledMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"
#include "rstl/pair.hpp"

CBSHurledMP1::CBSHurledMP1()
: mState(pas::kHS_Invalid)
, mKnockAngle(0.f)
, mAnimSeries(-1)
, mRotateSpeed(0.f)
, mRemTime(0.f)
, mCurTime(0.f)
, mLastTranslation(CVector3f::skZeroVector)
, mLandedDur(0.f)
, mNeedsRecover(false) {}

bool CBSHurledMP1::IsInAir(const CBodyControllerMP1& p1) const { return true; }

void CBSHurledMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCHurledCmdMP1* cmd =
      static_cast< const CBCHurledCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_Hurled));
  mState = pas::EHurledState(cmd->GetSkipLaunchState() != false);

  CActorMP1* owner = &bc.GetOwner();

  const CVector3f localDir = owner->GetTransform().TransposeRotate(cmd->GetHitDirection());
  float angle = CAbsAngle::FromRadians(atan2f(localDir.GetZ(), -localDir.GetX())).AsRadians();
  mKnockAngle = angle * 57.295776f;

  const CPASAnimParmData parms(pas::kAS_Hurled, CPASAnimParm::FromInt32(-1),
                               CPASAnimParm::FromReal32(mKnockAngle),
                               CPASAnimParm::FromEnum(mState));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());

  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));

  const CPASAnimState* hurledState = bc.GetAnimData()->GetAnimState(pas::kAS_Hurled);
  CPASAnimParm parm0(hurledState->GetAnimParmDataByIndex(best.mIndex, 0));
  mAnimSeries = parm0.GetInt32Value();

  GameLogicMP1(mgr).DeliverScriptMsg(owner, kInvalidUniqueId, kSM_Falling);
  GameLogicMP1(mgr).DeliverScriptMsg(owner, kInvalidUniqueId, kSM_Jumped);

  if (!close_enough(cmd->GetLaunchVelocity(), CVector3f::skZeroVector, 0.0001f)) {
    CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(*owner);
    if (actor != nullptr) {
      actor->SetMovementType(mgr, CPhysicsActorMP1::kMT_OffGround);
      actor->SetMomentumWR(mgr, actor->GetMass(mgr) * cmd->GetLaunchVelocity());
    }
  }

  CPASAnimParm parm1(hurledState->GetAnimParmDataByIndex(best.mIndex, 1));
  const float animAngle = (CMath::skPi / 180.f) * parm1.GetReal32Value();
  const float delta1 = CAbsAngle::FromRadians(angle - animAngle).AsRadians();
  const float delta2 = CAbsAngle::FromRadians(animAngle - angle).AsRadians();
  const float minAngle = rstl::min_val(delta1, delta2);
  const float flippedAngle =
      (CAbsAngle::FromRadians(angle - animAngle).AsRadians() > CMath::skPi) ? -minAngle : minAngle;
  mRemTime = 0.15f * bc.GetAnimTimeRemaining();
  mRotateSpeed = (mRemTime > __FLT_EPSILON__) ? flippedAngle / mRemTime : flippedAngle;
  mCurTime = 0.f;
  mNeedsRecover = false;
}

pas::EAnimationState CBSHurledMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                              CStateManager& mgr) {
  pas::EAnimationState state = GetBodyStateTransition(dt, bc);
  if (state == pas::kAS_Invalid) {
    mCurTime += dt;

    if (mRemTime > 0.f) {
      bc.SetDeltaRotation(CQuaternion::YawRotation(CRelAngle::FromRadians(mRotateSpeed * dt)));
      mRemTime -= dt;
    }

    if (bc.CommandMgr().GetCmd(kBSC_ExitState) != nullptr) {
      mNeedsRecover = true;
    }

    switch (mState) {
    case pas::kHS_KnockIntoAir: {
      if (bc.IsAnimationOver()) {
        const CPASAnimParmData parms(pas::kAS_Hurled, CPASAnimParm::FromInt32(mAnimSeries),
                                     CPASAnimParm::FromReal32(mKnockAngle),
                                     CPASAnimParm::FromEnum(1));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
        mState = pas::kHS_KnockLoop;
        mLandedDur = 0.f;
      }
      break;
    }
    case pas::kHS_KnockLoop:
      if (ShouldStartLand(bc, dt, mgr)) {
        mState = pas::kHS_KnockDown;
        PlayLandAnimation(bc, mgr);
      } else if (ShouldStartStrikeWall(bc)) {
        PlayStrikeWallAnimation(bc, mgr);

        CPatternedMP1* actor = TCastToPtr< CPatternedMP1 >(&bc.GetOwner());
        if (actor != nullptr) {
          actor->SetVelocityWR(mgr,
                               (2.f * dt * actor->GetGravityConstant()) * CVector3f::skDownVector);
        }
      } else if (mNeedsRecover) {
        Recover(mgr, bc, pas::kHS_Six);
      }
      break;
    case pas::kHS_StrikeWall:
      if (bc.IsAnimationOver()) {
        mState = pas::kHS_StrikeWallFallLoop;

        const CPASAnimParmData parms(pas::kAS_Hurled, CPASAnimParm::FromInt32(mAnimSeries),
                                     CPASAnimParm::FromReal32(mKnockAngle),
                                     CPASAnimParm::FromEnum(mState));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
        mLandedDur = 0.f;
      }
      break;
    case pas::kHS_StrikeWallFallLoop:
      if (ShouldStartLand(bc, dt, mgr)) {
        mState = pas::kHS_OutOfStrikeWall;
        PlayLandAnimation(bc, mgr);
      } else if (mNeedsRecover) {
        Recover(mgr, bc, pas::kHS_Seven);
      }
      break;
    case pas::kHS_Six:
    case pas::kHS_Seven: {
      CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner());
      if (actor != nullptr) {
        const float velocityScale = powf(0.9f, 60.f * dt);
        actor->SetVelocityWR(mgr, actor->GetVelocityWR(mgr) * velocityScale);
      }

      if (bc.IsAnimationOver()) {
        mState = pas::kHS_Invalid;
        state = pas::kAS_Locomotion;
      }

      break;
    }
    case pas::kHS_KnockDown:
    case pas::kHS_OutOfStrikeWall:
      if (bc.IsAnimationOver()) {
        mState = pas::kHS_Invalid;
        if (bc.GetFallState() == pas::kFS_Zero) {
          state = pas::kAS_Locomotion;
        } else {
          state = pas::kAS_LieOnGround;
        }
      }
      break;
    default:
      break;
    }
  }

  return state;
}

void CBSHurledMP1::Shutdown(CBodyControllerMP1& p1) {}

bool CBSHurledMP1::ShouldStartLand(CBodyControllerMP1& bc, float dt, CStateManager& mgr) {
  bool shouldStartLand = true;
  CPatternedMP1* const actor = TCastToPtr< CPatternedMP1 >(&bc.GetOwner());
  if (actor != nullptr) {
    shouldStartLand = false;
    if (actor->IsOnGround()) {
      shouldStartLand = true;
    } else {
      CVector3f translation = actor->GetTranslation();
      const bool notCloseEnough = !close_enough(translation, mLastTranslation, 0.0001f);
      if (!notCloseEnough && actor->GetVelocityWR(mgr).GetY() < 0.f) {
        mLandedDur += dt;
        if (mLandedDur >= 0.25f) {
          shouldStartLand = true;
        }
      } else {
        mLandedDur = 0.f;
      }

      mLastTranslation = actor->GetTranslation();
    }
  }

  return shouldStartLand;
}

bool CBSHurledMP1::ShouldStartStrikeWall(CBodyControllerMP1& bc) const {
  bool shouldStartStrikeWall = false;
  CPatternedMP1* patterned = TCastToPtr< CPatternedMP1 >(&bc.GetOwner());

  if (patterned->IsInCollision() && !patterned->IsOnGround()) {
    shouldStartStrikeWall = true;
  }

  return shouldStartStrikeWall;
}

void CBSHurledMP1::PlayLandAnimation(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CPASAnimParmData parms(pas::kAS_Hurled, CPASAnimParm::FromInt32(mAnimSeries),
                               CPASAnimParm::FromReal32(mKnockAngle),
                               CPASAnimParm::FromEnum(mState));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));

  const CPASAnimState* hurledState = bc.GetAnimData()->GetAnimState(pas::kAS_Hurled);
  CPASAnimParm parm3(hurledState->GetAnimParmDataByIndex(best.mIndex, 3));
  bc.SetFallState(static_cast< pas::EFallState >(parm3.GetEnumValue()));

  CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner());
  if (actor != nullptr) {
    GameLogicMP1(mgr).DeliverScriptMsg(actor, kInvalidUniqueId, kSM_OnFloor);
  }
}

void CBSHurledMP1::PlayStrikeWallAnimation(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CPASAnimParmData parms(pas::kAS_Hurled, CPASAnimParm::FromInt32(mAnimSeries),
                               CPASAnimParm::FromReal32(mKnockAngle), CPASAnimParm::FromEnum(3));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());

  if (best.first > __FLT_EPSILON__) {
    bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
    mState = pas::kHS_StrikeWall;
  }
}

void CBSHurledMP1::Recover(CStateManager& mgr, CBodyControllerMP1& bc, pas::EHurledState state) {
  const CPASAnimParmData parms(pas::kAS_Hurled, CPASAnimParm::FromInt32(mAnimSeries),
                               CPASAnimParm::FromReal32(mKnockAngle),
                               CPASAnimParm::FromEnum(state));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());

  if (best.first > __FLT_EPSILON__) {
    bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
    mState = state;

    CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner());
    if (actor != nullptr) {
      actor->SetConstantForceWR(mgr, CVector3f::skZeroVector);
    }
  }

  mNeedsRecover = false;
}

pas::EAnimationState CBSHurledMP1::GetBodyStateTransition(float p1, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1* cmdMgr = &bc.CommandMgr();
  if (cmdMgr->GetCmd(kBSC_NextState) != nullptr) {
    return pas::kAS_LieOnGround;
  }

  if (mCurTime > 0.25f) {
    if (CBCHurledCmdMP1* const hurled = static_cast< CBCHurledCmdMP1* >(cmdMgr->Cmd(kBSC_Hurled))) {
      hurled->SetSkipLaunchState(true);
      return pas::kAS_Hurled;
    }
  }

  return pas::kAS_Invalid;
}
