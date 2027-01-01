#include "MetroidPrime/BodyState/CBSLoopAttackMP1.hpp"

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

CBSLoopAttackMP1::CBSLoopAttackMP1()
: mState(pas::kLS_Invalid)
, mLoopAttackType(pas::kLAT_Invalid)
, mWaitForAnimOver(false)
, mAdvance(false) {}

void CBSLoopAttackMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCLoopAttackCmdMP1* cmd =
      static_cast< const CBCLoopAttackCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_LoopAttack));

  mLoopAttackType = cmd->GetAttackType();
  mWaitForAnimOver = cmd->WaitForAnimOver() == 1;
  mAdvance = false;

  if (bc.GetLocomotionType() == pas::kLT_Crouch) {
    mState = pas::kLS_Loop;
    const CPASAnimParmData parms(pas::kAS_LoopAttack, CPASAnimParm::FromEnum(mState),
                                 CPASAnimParm::FromEnum(mLoopAttackType));
    bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());

  } else {
    mState = pas::kLS_Begin;
    const CPASAnimParmData parms(pas::kAS_LoopAttack, CPASAnimParm::FromEnum(mState),
                                 CPASAnimParm::FromEnum(mLoopAttackType));
    const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
    if (best.first > __FLT_EPSILON__) {
      bc.SetCurrentAnimation(
          CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
    } else {
      mState = pas::kLS_Loop;
      const CPASAnimParmData loopParms(pas::kAS_LoopAttack, CPASAnimParm::FromEnum(mState),
                                       CPASAnimParm::FromEnum(mLoopAttackType));
      bc.LoopBestAnimation(loopParms, bc.GetOwner().Area()->Random());
    }
  }
}

pas::EAnimationState CBSLoopAttackMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                  CStateManager& mgr) {
  pas::EAnimationState st = GetBodyStateTransition(dt, bc);

  if (st == pas::kAS_Invalid) {
    CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
    const bool exitRequested = commandMgr.GetCmd(kBSC_ExitState) != nullptr;
    bool advance = GetAdvance();
    advance |= exitRequested;
    mAdvance = advance;
    if (mAdvance) {
      bc.DisableLooping();
    }

    switch (mState) {
    case pas::kLS_Begin:
      if (mAdvance && (!mWaitForAnimOver || bc.IsAnimationOver())) {
        mState = pas::kLS_Invalid;
        st = pas::kAS_Locomotion;
      } else if (bc.IsAnimationOver()) {
        const CPASAnimParmData parms(pas::kAS_LoopAttack, CPASAnimParm::FromEnum(1),
                                     CPASAnimParm::FromEnum(mLoopAttackType));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
        mState = pas::kLS_Loop;
      } else {
        if (commandMgr.GetTargetVector().IsNonZero()) {
          bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
        }
      }
      break;
    case pas::kLS_Loop:
      if (mAdvance && (!mWaitForAnimOver || bc.IsAnimationOver())) {
        if (bc.GetLocomotionType() != pas::kLT_Crouch) {
          const CPASAnimParmData parms(pas::kAS_LoopAttack, CPASAnimParm::FromEnum(2),
                                       CPASAnimParm::FromEnum(mLoopAttackType));
          bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
          mState = pas::kLS_End;
        } else {
          mState = pas::kLS_Invalid;
          st = pas::kAS_Locomotion;
        }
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

void CBSLoopAttackMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSLoopAttackMP1::GetBodyStateTransition(float dt,
                                                              CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
  if (cmdMgr.GetCmd(kBSC_Hurled)) {
    return pas::kAS_Hurled;
  }
  if (cmdMgr.GetCmd(kBSC_KnockDown)) {
    return pas::kAS_Fall;
  }
  if (cmdMgr.GetCmd(kBSC_LoopHitReaction)) {
    return pas::kAS_LoopReaction;
  }
  if (cmdMgr.GetCmd(kBSC_KnockBack)) {
    return pas::kAS_KnockBack;
  }
  if (cmdMgr.GetCmd(kBSC_Locomotion)) {
    return pas::kAS_Locomotion;
  }

  if (mState == pas::kLS_End) {
    if (cmdMgr.GetCmd(kBSC_MeleeAttack)) {
      return pas::kAS_MeleeAttack;
    }
    if (cmdMgr.GetCmd(kBSC_ProjectileAttack)) {
      return pas::kAS_ProjectileAttack;
    }
    if (cmdMgr.GetCmd(kBSC_LoopAttack)) {
      return pas::kAS_LoopAttack;
    }
    if (cmdMgr.GetCmd(kBSC_Step)) {
      return pas::kAS_Step;
    }
    if (cmdMgr.GetMoveVector().IsNonZero()) {
      return pas::kAS_Locomotion;
    }
    if (cmdMgr.GetFaceVector().IsNonZero()) {
      return pas::kAS_Turn;
    }
  }

  return pas::kAS_Invalid;
}

bool CBSLoopAttackMP1::CanShoot() const { return true; }
