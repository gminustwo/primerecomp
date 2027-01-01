#include "MetroidPrime/BodyState/CBSStepMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"

CBSStepMP1::CBSStepMP1()
: mAllowTransitionToLocomotion(true) {}

void CBSStepMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCStepCmdMP1* cmd = static_cast< const CBCStepCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_Step));
  const CPASAnimParmData parms(pas::kAS_Step, CPASAnimParm::FromEnum(cmd->GetStepDirection()),
                               CPASAnimParm::FromEnum(cmd->GetStepType()));
  bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
  SetAllowTransitionToLocomotion(cmd->Get_xc());
}

pas::EAnimationState CBSStepMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
    if (commandMgr.GetTargetVector().IsNonZero()) {
      bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
    }
  }
  return st;
}

void CBSStepMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSStepMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();

  if (commandMgr.GetCmd(kBSC_Hurled)) {
    return pas::kAS_Hurled;
  }
  if (commandMgr.GetCmd(kBSC_KnockDown)) {
    return pas::kAS_Fall;
  }
  if (commandMgr.GetCmd(kBSC_LoopHitReaction)) {
    return pas::kAS_LoopReaction;
  }
  if (commandMgr.GetCmd(kBSC_KnockBack)) {
    return pas::kAS_KnockBack;
  }
  if (commandMgr.GetCmd(kBSC_Locomotion)) {
    return pas::kAS_Locomotion;
  }
  if (commandMgr.GetCmd(kBSC_Generate)) {
    return pas::kAS_Generate;
  }
  if (commandMgr.GetCmd(kBSC_MeleeAttack)) {
    return pas::kAS_MeleeAttack;
  }
  if (commandMgr.GetCmd(kBSC_ProjectileAttack)) {
    return pas::kAS_ProjectileAttack;
  }
  if (commandMgr.GetCmd(kBSC_LoopAttack)) {
    return pas::kAS_LoopAttack;
  }
  if (commandMgr.GetCmd(kBSC_Jump)) {
    return pas::kAS_Jump;
  }
  if (commandMgr.GetCmd(kBSC_LoopReaction)) {
    return pas::kAS_LoopReaction;
  }
  if (commandMgr.GetCmd(kBSC_Scripted)) {
    return pas::kAS_Scripted;
  }
  if (GetAllowTransitionToLocomotion() &&
      (bc.IsAnimationOver() || commandMgr.GetCmd(kBSC_NextState))) {
    return pas::kAS_Locomotion;
  }
  return pas::kAS_Invalid;
}

bool CBSStepMP1::CanShoot() const { return true; }
