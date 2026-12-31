#include "MetroidPrime/BodyState/CBSJumpMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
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
#include "rstl/pair.hpp"

CBSJumpMP1::CBSJumpMP1()
: mState(pas::kJS_Invalid)
, mJumpType(pas::kJT_Invalid)
, mWaypoint1(CVector3f::skZeroVector)
, mVelocity(CVector3f::skZeroVector)
, mWaypoint2(CVector3f::skZeroVector)
, mApplyLaunchVel(false)
, mWallJump(false)
, mWallBounceRight(false)
, mHasWallBounced(false)
, mStartInJumpLoop(false) {}

bool CBSJumpMP1::IsInAir(const CBodyControllerMP1& bc) const {
  return mState == pas::kJS_AmbushJump || mState == pas::kJS_Loop;
}

bool CBSJumpMP1::ApplyAnimationDeltas() const {
  return mState != pas::kJS_AmbushJump && mState != pas::kJS_Loop;
}

bool CBSJumpMP1::CanShoot() const {
  return mState == pas::kJS_AmbushJump || mState == pas::kJS_Loop;
}

void CBSJumpMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCJumpCmdMP1* cmd = static_cast< const CBCJumpCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_Jump));
  mJumpType = cmd->GetJumpType();
  mWaypoint1 = cmd->GetJumpTarget();
  mWaypoint2 = cmd->GetSecondJumpTarget();
  mWallJump = cmd->IsWallJump();
  mStartInJumpLoop = cmd->StartInJumpLoop();
  mFaceTarget = cmd->GetFaceTarget();
  mApplyLaunchVel = false;
  mHasWallBounced = false;

  if (mWallJump) {
    CVector3f toWall = mWaypoint1;
    toWall -= bc.GetOwner().GetTranslation();
    const CVector3f toFinal(mWaypoint2.GetX() - mWaypoint1.GetX(),
                            mWaypoint2.GetY() - mWaypoint1.GetY(),
                            mWaypoint2.GetZ() - mWaypoint1.GetZ());
    const CVector3f cross = CVector3f::Cross(toWall, CVector3f::skUpVector);
    mWallBounceRight = CVector3f::Dot(cross, toFinal) < 0.f;
  }

  if (!cmd->StartInJumpLoop()) {
    mState = pas::kJS_IntoJump;
    CPASAnimParmData parms(pas::kAS_Jump, CPASAnimParm::FromEnum(mState),
                           CPASAnimParm::FromEnum(mJumpType));
    bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
  } else {
    TakeOff(mgr, bc);
  }
}

void CBSJumpMP1::TakeOff(CStateManager& mgr, CBodyControllerMP1& bc) {
  CPASAnimParmData ambushParms(pas::kAS_Jump, CPASAnimParm::FromEnum(1),
                               CPASAnimParm::FromEnum(mJumpType));
  const CPASSearchResult best = bc.FindBestAnimation(ambushParms, bc.GetOwner().Area()->Random());

  if (best.first > 99.f) {
    mState = pas::kJS_AmbushJump;
    bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  } else {
    mState = pas::kJS_Loop;
    CPASAnimParmData loopParms(pas::kAS_Jump, CPASAnimParm::FromEnum(mState),
                               CPASAnimParm::FromEnum(mJumpType));
    bc.LoopBestAnimation(loopParms, bc.GetOwner().Area()->Random());
  }

  if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    actor->SetMovementType(mgr, CPhysicsActorMP1::kMT_OffGround);
    GameLogicMP1(mgr).DeliverScriptMsg(actor, kInvalidUniqueId, kSM_Jumped);
    CVector3f vel = actor->GetVelocityWR(mgr);
    mApplyLaunchVel = false;
    mVelocity = vel;
  }
}

pas::EAnimationState CBSJumpMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  pas::EAnimationState state = GetBodyStateTransition(dt, bc);
  if (state == pas::kAS_Invalid) {
    switch (mState) {
    case pas::kJS_IntoJump:
      if (bc.IsAnimationOver()) {
        TakeOff(mgr, bc);
      } else if (mFaceTarget && bc.CommandMgr().GetTargetVector().IsNonZero()) {
        bc.FaceDirection(mgr, bc.CommandMgr().GetTargetVector(), dt);
      }
      break;
    case pas::kJS_AmbushJump: {
      if (!mApplyLaunchVel) {
        CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner());
        if (actor != nullptr) {
          actor->SetMomentumWR(mgr, actor->GetMass(mgr) * mVelocity);
        }
        mApplyLaunchVel = true;
      }

      CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
      if (cmdMgr.GetTargetVector().IsNonZero()) {
        bc.FaceDirection(mgr, cmdMgr.GetTargetVector(), dt);
      }

      if (bc.IsAnimationOver()) {
        mState = pas::kJS_Loop;
        const CPASAnimParmData parms(pas::kAS_Jump, CPASAnimParm::FromEnum(mState),
                                     CPASAnimParm::FromEnum(mJumpType));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
      } else if (!CheckForWallBounce(bc, mgr)) {
        CheckForLand(bc, mgr);
      }
      break;
    }
    case pas::kJS_Loop: {
      if (!mApplyLaunchVel) {
        CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner());
        if (actor != nullptr) {
          actor->SetMomentumWR(mgr, actor->GetMass(mgr) * mVelocity);
        }
        mApplyLaunchVel = true;
      }

      CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
      if (cmdMgr.GetTargetVector().IsNonZero()) {
        bc.FaceDirection(mgr, cmdMgr.GetTargetVector(), dt);
      }

      if (!CheckForWallBounce(bc, mgr)) {
        CheckForLand(bc, mgr);
      }
      break;
    }
    case pas::kJS_WallBounceLeft:
    case pas::kJS_WallBounceRight:
      if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
        actor->Stop(mgr);
        actor->SetConstantForceWR(mgr, CVector3f::skZeroVector);
      }

      if (bc.IsAnimationOver()) {
        GameLogicMP1(mgr).DeliverScriptMsg(&bc.GetOwner(), kInvalidUniqueId, kSM_Falling);
        mState = pas::kJS_Loop;

        const CPASAnimParmData parms(pas::kAS_Jump, CPASAnimParm::FromEnum(mState),
                                     CPASAnimParm::FromEnum(mJumpType));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
        mHasWallBounced = true;

        if (CPatternedMP1* actor = TCastToPtr< CPatternedMP1 >(&bc.GetOwner())) {
          const CVector3f d = mWaypoint2 - actor->GetTranslation();
          const float factor = CMath::SqrtF(actor->GetGravityConstant() / (-2.f * d.GetY()));
          actor->SetVelocityWR(mgr, CVector3f(factor * d.GetX(), 0.f, factor * d.GetZ()));
          actor->SetMovementType(mgr, CPhysicsActorMP1::kMT_OffGround);
        }
      }
      break;
    case pas::kJS_OutOfJump:
      if (bc.IsAnimationOver()) {
        mState = pas::kJS_Invalid;
        state = pas::kAS_Locomotion;
      }
      break;
    default:
      break;
    }
  }

  return state;
}

void CBSJumpMP1::Shutdown(CBodyControllerMP1& bc) {}

void CBSJumpMP1::CheckForLand(CBodyControllerMP1& bc, CStateManager& mgr) {
  if (CPatternedMP1* patterned = TCastToPtr< CPatternedMP1 >(&bc.GetOwner())) {
    if (patterned->IsInCollision() || patterned->IsOnGround()) {
      mState = pas::kJS_OutOfJump;
      CPASAnimParmData parms(pas::kAS_Jump, CPASAnimParm::FromEnum(mState),
                             CPASAnimParm::FromEnum(mJumpType));
      bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
      GameLogicMP1(mgr).DeliverScriptMsg(patterned, kInvalidUniqueId, kSM_OnFloor);
    }
  }
}

bool CBSJumpMP1::CheckForWallBounce(CBodyControllerMP1& bc, CStateManager& mgr) {
  bool ret = false;
  if (mWallJump && !mHasWallBounced) {
    if (CPatternedMP1* patterned = TCastToPtr< CPatternedMP1 >(&bc.GetOwner())) {
      const float distToWall = (mWaypoint1 - patterned->GetTranslation()).Magnitude();
      const CAABox box = patterned->GetBoundingBox();
      const float xExtent = 0.5f * (box.GetMaxPoint().GetX() - box.GetMinPoint().GetX());

      if (distToWall < 1.414f * xExtent ||
          (patterned->IsInCollision() && distToWall < 3.f * xExtent)) {
        pas::EJumpState state = pas::kJS_WallBounceLeft;
        if (mWallBounceRight) {
          state = pas::kJS_WallBounceRight;
        }
        mState = state;

        const CPASAnimParmData parms(pas::kAS_Jump, CPASAnimParm::FromEnum(mState),
                                     CPASAnimParm::FromEnum(mJumpType));
        bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
        GameLogicMP1(mgr).DeliverScriptMsg(patterned, kInvalidUniqueId, kSM_OnFloor);
        ret = true;
      }
    }
  }
  return ret;
}

pas::EAnimationState CBSJumpMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
  if (CBCHurledCmdMP1* hurled = static_cast< CBCHurledCmdMP1* >(cmdMgr.Cmd(kBSC_Hurled))) {
    hurled->SetSkipLaunchState(true);
    return pas::kAS_Hurled;
  }
  if (cmdMgr.GetCmd(kBSC_KnockDown) != nullptr) {
    return pas::kAS_Fall;
  }
  if (cmdMgr.GetCmd(kBSC_Jump) != nullptr &&
      bc.GetBodyType() == CBodyStateInfoMP1::kBT_WallWalker) {
    return pas::kAS_Jump;
  }
  return pas::kAS_Invalid;
}
