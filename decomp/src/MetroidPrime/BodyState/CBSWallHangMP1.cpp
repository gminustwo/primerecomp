#include "MetroidPrime/BodyState/CBSWallHangMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"

CBSWallHangMP1::CBSWallHangMP1()
: mState(pas::kWHS_Invalid)
, mWpId(kInvalidUniqueId)
, mLaunchVel(CVector3f::skZeroVector)
, mLaunched(false)
, mNeedsExit(false) {}

void CBSWallHangMP1::SetLaunchVelocity(CBodyControllerMP1& bc, CStateManager& mgr) {
  if (!mLaunched) {
    if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
      actor->SetVelocityWR(mgr, mLaunchVel);
      actor->SetMomentumWR(mgr, actor->GetMass(mgr) * mLaunchVel);
    }
    mLaunched = true;
  }
}

bool CBSWallHangMP1::IsInAir(const CBodyControllerMP1& bc) const {
  return mState == pas::kWHS_JumpArc || mState == pas::kWHS_JumpAirLoop ||
         mState == pas::kWHS_OutOfWallHangTurn || mState == pas::kWHS_DetachJumpLoop;
}

bool CBSWallHangMP1::ApplyAnimationDeltas() const {
  return mState == pas::kWHS_IntoJump || mState == pas::kWHS_IntoWallHang ||
         mState == pas::kWHS_WallHang || mState == pas::kWHS_Five ||
         mState == pas::kWHS_OutOfWallHang || mState == pas::kWHS_DetachOutOfJump;
}

bool CBSWallHangMP1::CanShoot() const { return mState == pas::kWHS_WallHang; }

bool CBSWallHangMP1::ApplyGravity() const {
  return mState != pas::kWHS_WallHang && mState != pas::kWHS_IntoWallHang &&
         mState != pas::kWHS_OutOfWallHang;
}

void CBSWallHangMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCWallHangCmdMP1* cmd =
      static_cast< const CBCWallHangCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_WallHang));
  mState = pas::kWHS_IntoJump;
  mWpId = cmd->GetTarget();
  mNeedsExit = false;
  const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
  bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
}

pas::EAnimationState CBSWallHangMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                CStateManager& mgr) {
  pas::EAnimationState state = GetBodyStateTransition(dt, bc);
  if (state == pas::kAS_Invalid) {
    switch (mState) {
    case pas::kWHS_IntoJump:
      if (bc.IsAnimationOver()) {
        const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(1));
        const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
        if (best.first > 0.f) {
          mState = pas::kWHS_JumpArc;
          bc.SetCurrentAnimation(
              CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
        } else {
          mState = pas::kWHS_JumpAirLoop;
          const CPASAnimParmData loopParms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
          bc.LoopBestAnimation(loopParms, bc.GetOwner().Area()->Random());
        }

        if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
          GameLogicMP1(mgr).DeliverScriptMsg(actor, kInvalidUniqueId, kSM_Jumped);
          if (const CActorMP1* waypoint =
                  TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mWpId))) {
            const CVector3f toWaypoint = waypoint->GetTranslation() - actor->GetTranslation();
            if (!(toWaypoint.GetY() < 0.f)) {
              const float gravity = -actor->GetConstantForceWR(mgr).GetY() / actor->GetMass(mgr);
              const float zVel = CMath::SqrtF(2.f * gravity * toWaypoint.GetY());
              const float invTime = 1.f / (zVel / gravity);
              mLaunched = false;
              mLaunchVel =
                  CVector3f(invTime * toWaypoint.GetX(), zVel, invTime * toWaypoint.GetZ());
            }
          }
        }
      }
      break;
    case pas::kWHS_JumpArc:
      SetLaunchVelocity(bc, mgr);
      if (bc.IsAnimationOver()) {
        mState = pas::kWHS_JumpAirLoop;
        const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
      } else {
        CheckForWall(bc, mgr);
      }
      break;
    case pas::kWHS_JumpAirLoop:
      SetLaunchVelocity(bc, mgr);
      if (!CheckForWall(bc, mgr)) {
        CheckForLand(bc, mgr);
      }
      break;
    case pas::kWHS_IntoWallHang:
      if (bc.IsAnimationOver()) {
        mState = pas::kWHS_WallHang;
        const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
      } else if (bc.CommandMgr().GetCmd(kBSC_ExitState) != nullptr) {
        mNeedsExit = true;
      }
      break;
    case pas::kWHS_WallHang: {
      CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
      if (cmdMgr.GetTargetVector().IsNonZero()) {
        if (const CActorMP1* waypoint =
                TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mWpId))) {
          if (const CActorMP1* actor = TCastToPtr< CActorMP1 >(&bc.GetOwner())) {
            const CVector3f lookDir = cmdMgr.GetTargetVector().AsNormalized();
            const float actorDot = CVector3f::Dot(actor->GetTransform().GetColumn(2),
                                                  waypoint->GetTransform().GetColumn(2));
            const float lookDot = CVector3f::Dot(lookDir, waypoint->GetTransform().GetColumn(2));
            if (actorDot < -0.5f || lookDot > 0.5f) {
              bc.FaceDirection(mgr, -lookDir, dt);
            }
          }
        }
      }

      if (cmdMgr.GetCmd(kBSC_ExitState) != nullptr || mNeedsExit) {
        mState = pas::kWHS_OutOfWallHang;
        const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
        bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
      }
      FixInPlace(bc, mgr);
      break;
    }
    case pas::kWHS_Five:
      if (bc.IsAnimationOver()) {
        mState = pas::kWHS_WallHang;
        const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
      }
      FixInPlace(bc, mgr);
      break;
    case pas::kWHS_OutOfWallHang:
      if (bc.IsAnimationOver()) {
        const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(7));
        const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
        if (best.first > 0.f) {
          mState = pas::kWHS_OutOfWallHangTurn;
          bc.SetCurrentAnimation(
              CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
        } else {
          mState = pas::kWHS_DetachJumpLoop;
          const CPASAnimParmData loopParms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
          bc.LoopBestAnimation(loopParms, bc.GetOwner().Area()->Random());
        }

        if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
          GameLogicMP1(mgr).DeliverScriptMsg(actor, kInvalidUniqueId, kSM_Jumped);
          mLaunched = false;
          if (const CActorMP1* waypoint =
                  TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mWpId))) {
            mLaunchVel = 15.f * waypoint->GetTransform().GetColumn(2);
            mLaunchVel.SetY(5.f);
          } else {
            mLaunchVel = -15.f * actor->GetTransform().GetColumn(2);
          }
          actor->SetAngularMomentumWR(mgr, CAxisAngle::ZeroRotation());
        }
      }
      break;
    case pas::kWHS_OutOfWallHangTurn:
      SetLaunchVelocity(bc, mgr);
      if (bc.IsAnimationOver()) {
        mState = pas::kWHS_DetachJumpLoop;
        const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
      } else {
        CheckForLand(bc, mgr);
      }
      break;
    case pas::kWHS_DetachJumpLoop:
      SetLaunchVelocity(bc, mgr);
      CheckForLand(bc, mgr);
      break;
    case pas::kWHS_DetachOutOfJump:
      if (bc.IsAnimationOver()) {
        mState = pas::kWHS_Invalid;
        state = pas::kAS_Locomotion;
      }
      break;
    default:
      break;
    }
  }
  return state;
}

void CBSWallHangMP1::Shutdown(CBodyControllerMP1& bc) {}

bool CBSWallHangMP1::CheckForWall(CBodyControllerMP1& bc, CStateManager& mgr) {
  bool result = false;
  if (CPatternedMP1* actor = TCastToPtr< CPatternedMP1 >(&bc.GetOwner())) {
    const CActorMP1* waypoint =
        TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mWpId));
    float magSq = 10.f;
    if (waypoint != nullptr) {
      magSq = (waypoint->GetTranslation() - actor->GetTranslation()).MagSquared();
    }

    if (magSq < 1.f || actor->IsInCollision()) {
      mState = pas::kWHS_IntoWallHang;
      const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
      const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
      bc.SetCurrentAnimation(
          CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
      actor->SetVelocityWR(mgr, CVector3f::skZeroVector);
      actor->SetConstantForceWR(mgr, CVector3f::skZeroVector);
      GameLogicMP1(mgr).DeliverScriptMsg(actor, kInvalidUniqueId, kSM_OnFloor);
      result = true;
    }
  }
  return result;
}

bool CBSWallHangMP1::CheckForLand(CBodyControllerMP1& bc, CStateManager& mgr) {
  bool result = false;
  if (CPatternedMP1* actor = TCastToPtr< CPatternedMP1 >(&bc.GetOwner())) {
    if (actor->IsInCollision() || actor->IsOnGround()) {
      mState = pas::kWHS_DetachOutOfJump;
      const CPASAnimParmData parms(pas::kAS_WallHang, CPASAnimParm::FromEnum(mState));
      bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
      GameLogicMP1(mgr).DeliverScriptMsg(actor, kInvalidUniqueId, kSM_OnFloor);
      result = true;
    }
  }
  return result;
}

void CBSWallHangMP1::FixInPlace(CBodyControllerMP1& bc, CStateManager& mgr) const {
  if (CPatternedMP1* actor = TCastToPtr< CPatternedMP1 >(&bc.GetOwner())) {
    actor->SetMomentumWR(mgr, CVector3f::skZeroVector);
    actor->SetVelocityWR(mgr, CVector3f::skZeroVector);
  }
}

pas::EAnimationState CBSWallHangMP1::GetBodyStateTransition(float dt,
                                                            CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
  if (cmdMgr.GetCmd(kBSC_Hurled) != nullptr) {
    return pas::kAS_Hurled;
  }
  if (cmdMgr.GetCmd(kBSC_KnockDown) != nullptr) {
    return pas::kAS_Fall;
  }
  return pas::kAS_Invalid;
}
