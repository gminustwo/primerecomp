#include "MetroidPrime/BodyState/CBSLoopReactionMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"

CBSLoopReactionMP1::CBSLoopReactionMP1()
: mState(pas::kLS_Invalid)
, mReactionType(pas::kRT_Invalid)
, mLoopHit(false) {}

void CBSLoopReactionMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();

  const CBodyStateCmdMP1* cmd = commandMgr.GetCmd(kBSC_LoopReaction);
  if (cmd) {
    mReactionType = static_cast< const CBCLoopReactionCmdMP1* >(cmd)->GetReactionType();
    mLoopHit = false;
  } else {
    cmd = commandMgr.GetCmd(kBSC_LoopHitReaction);
    mReactionType = static_cast< const CBCLoopHitReactionCmdMP1* >(cmd)->GetReactionType();
    mLoopHit = true;
  }

  mState = pas::kLS_Begin;
  const CPASAnimParmData parms(pas::kAS_LoopReaction, CPASAnimParm::FromEnum(mReactionType),
                               CPASAnimParm::FromEnum(mState));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());

  if (best.first > __FLT_EPSILON__) {
    bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  } else {
    mState = pas::kLS_Loop;
    CPASAnimParmData loopParms(pas::kAS_LoopReaction, CPASAnimParm::FromEnum(mReactionType),
                               CPASAnimParm::FromEnum(mState));
    bc.LoopBestAnimation(loopParms, bc.GetOwner().Area()->Random());
  }
}

pas::EAnimationState CBSLoopReactionMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                    CStateManager& mgr) {
  pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();

    switch (mState) {
    case pas::kLS_Begin:
      if (commandMgr.GetCmd(kBSC_ExitState)) {
        if (PlayExitAnimation(bc, mgr)) {
          mState = pas::kLS_End;
        } else {
          mState = pas::kLS_Invalid;
          st = pas::kAS_Locomotion;
        }
      } else {
        if (bc.IsAnimationOver()) {
          const CPASAnimParmData parms(pas::kAS_LoopReaction, CPASAnimParm::FromEnum(mReactionType),
                                       CPASAnimParm::FromEnum(1));
          bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
          mState = pas::kLS_Loop;
        } else if (commandMgr.GetTargetVector().IsNonZero()) {
          bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
        }
      }
      break;
    case pas::kLS_Loop:
      if (commandMgr.GetCmd(kBSC_ExitState)) {
        if (PlayExitAnimation(bc, mgr)) {
          mState = pas::kLS_End;
        } else {
          mState = pas::kLS_Invalid;
          st = pas::kAS_Locomotion;
        }
      } else if (commandMgr.GetTargetVector().IsNonZero()) {
        bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
      }
      break;
    case pas::kLS_End:
      if (bc.IsAnimationOver()) {
        mState = pas::kLS_Invalid;
        st = pas::kAS_Locomotion;
      }
      break;
    default:
      break;
    }
  }
  return st;
}

void CBSLoopReactionMP1::Shutdown(CBodyControllerMP1& p1) {}

bool CBSLoopReactionMP1::PlayExitAnimation(CBodyControllerMP1& bc, CStateManager& mgr) const {

  const CPASAnimParmData parms(pas::kAS_LoopReaction, CPASAnimParm::FromEnum(int(mReactionType)),
                               CPASAnimParm::FromEnum(2));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  if (best.first > 0.f) {
    bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
    return true;
  }
  return false;
}

pas::EAnimationState CBSLoopReactionMP1::GetBodyStateTransition(float dt,
                                                                CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
  if (commandMgr.GetCmd(kBSC_Hurled)) {
    return pas::kAS_Hurled;
  }
  if (commandMgr.GetCmd(kBSC_KnockDown)) {
    return pas::kAS_Fall;
  }
  if (commandMgr.GetCmd(kBSC_KnockBack)) {
    return pas::kAS_KnockBack;
  }
  if (!mLoopHit && commandMgr.GetCmd(kBSC_Locomotion)) {
    return pas::kAS_Locomotion;
  }

  if (mState == pas::kLS_End) {
    if (commandMgr.GetCmd(kBSC_MeleeAttack)) {
      return pas::kAS_MeleeAttack;
    }
    if (commandMgr.GetCmd(kBSC_ProjectileAttack)) {
      return pas::kAS_ProjectileAttack;
    }
    if (commandMgr.GetCmd(kBSC_LoopAttack)) {
      return pas::kAS_LoopAttack;
    }
    if (commandMgr.GetCmd(kBSC_Step)) {
      return pas::kAS_Step;
    }
    if (commandMgr.GetMoveVector().IsNonZero()) {
      return pas::kAS_Locomotion;
    }
    if (commandMgr.GetFaceVector().IsNonZero()) {
      return pas::kAS_Turn;
    }
  }
  return pas::kAS_Invalid;
}
