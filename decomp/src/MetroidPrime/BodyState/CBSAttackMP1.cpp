#include "MetroidPrime/BodyState/CBSAttackMP1.hpp"

#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"

CBSAttackMP1::CBSAttackMP1()
: mNextState(pas::kAS_Invalid)
, mSlide(pas::kSlide_Invalid, CVector3f::skZeroVector)
, mTargetPos(CVector3f::skZeroVector)
, mAlignTargetPosStartTime(-1.f)
, mAlignTargetPosTime(-1.f)
, mCurTime(0.f) {}

void CBSAttackMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCMeleeAttackCmdMP1* cmd =
      static_cast< const CBCMeleeAttackCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_MeleeAttack));
  const CPASAnimParmData parms(pas::kAS_MeleeAttack,
                               CPASAnimParm::FromEnum(cmd->GetAttackSeverity()),
                               CPASAnimParm::FromEnum(bc.GetLocomotionType()));

  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  if (cmd->HasAttackTargetPos()) {
    mTargetPos = cmd->GetAttackTargetPos();

    CCharAnimTime evTime = bc.GetOwner().GetAnimationData()->GetTimeOfUserEvent(
        kUE_AlignTargetPosStart, CCharAnimTime::Infinity());
    mAlignTargetPosStartTime = (evTime != CCharAnimTime::Infinity()) ? evTime.GetSeconds() : 0.f;

    CCharAnimTime evTime2 = bc.GetOwner().GetAnimationData()->GetTimeOfUserEvent(
        kUE_AlignTargetPos, CCharAnimTime::Infinity());
    mAlignTargetPosTime =
        (evTime2 != CCharAnimTime::Infinity()) ? evTime2.GetSeconds() : bc.GetAnimTimeRemaining();
  } else {
    mTargetPos = CVector3f::skZeroVector;
    mAlignTargetPosTime = -1.f;
    mAlignTargetPosStartTime = -1.f;
  }

  mNextState = pas::kAS_Locomotion;
  mCurTime = 0.f;
}

pas::EAnimationState CBSAttackMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                              CStateManager& mgr) {
  mCurTime += dt;
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
  if (st == pas::kAS_Invalid) {
    if (commandMgr.GetTargetVector().IsNonZero()) {
      bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
    }
    AlignTargetPosition(dt, bc, mgr);
  } else if (st == pas::kAS_Slide) {
    commandMgr.DeliverCmd(mSlide);
  }
  return st;
}

void CBSAttackMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSAttackMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) {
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
  if (const CBCSlideCmdMP1* cmd = static_cast< const CBCSlideCmdMP1* >(cmdMgr.GetCmd(kBSC_Slide))) {
    mSlide = *cmd;
    mNextState = pas::kAS_Slide;
  }
  if (cmdMgr.GetCmd(kBSC_Generate)) {
    return pas::kAS_Generate;
  }
  if (bc.IsAnimationOver()) {
    if (cmdMgr.GetCmd(kBSC_MeleeAttack)) {
      return pas::kAS_MeleeAttack;
    }
    if (cmdMgr.GetCmd(kBSC_ProjectileAttack)) {
      return pas::kAS_ProjectileAttack;
    }
    if (cmdMgr.GetCmd(kBSC_LoopAttack)) {
      return pas::kAS_LoopAttack;
    }
    return mNextState;
  }
  if (cmdMgr.GetCmd(kBSC_NextState)) {
    return mNextState;
  }
  return pas::kAS_Invalid;
}

void CBSAttackMP1::AlignTargetPosition(float dt, CBodyControllerMP1& bc, CStateManager& mgr) const {
  if (!mTargetPos.IsNonZero()) {
    return;
  }

  if (mCurTime >= mAlignTargetPosStartTime && mCurTime <= mAlignTargetPosTime) {

    if (CPhysicsActorMP1* act = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
      CVector3f delta = mTargetPos - act->GetTranslation();
      const float dur = mAlignTargetPosTime - mAlignTargetPosStartTime;
      CVector3f deltaMod = (dur > 0.f) ? (delta * (dt / dur)) : delta;

      CVector3f impulse =
          act->GetMoveToORImpulseWR(mgr, act->GetTransform().TransposeRotate(deltaMod), dt);
      act->ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
    }
  }
}

CBSAttackMP1::~CBSAttackMP1() {}

bool CBSAttackMP1::CanShoot() const { return false; }
