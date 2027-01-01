#include "MetroidPrime/BodyState/CBSGenerateMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"

CBSGenerateMP1::CBSGenerateMP1()
: mAllowKnockBack(false)
, mAllowTransitionToLocomotion(true) {}

void CBSGenerateMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCGenerateCmdMP1* cmd =
      static_cast< const CBCGenerateCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_Generate));

  int anim;
  if (!cmd->UseSpecialAnimId()) {
    const CPASAnimParmData parms(pas::kAS_Generate, CPASAnimParm::FromEnum(cmd->GetGenerateType()));
    const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
    anim = best.second;
  } else {
    anim = cmd->GetSpecialAnimId();
  }

  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(anim, CAnimPlaybackParmsMP1::kL_No, false));
  mAllowKnockBack = cmd->Get_x25();
  SetAllowTransitionToLocomotion(cmd->Get_xc());
}

pas::EAnimationState CBSGenerateMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
    if (commandMgr.GetTargetVector().IsNonZero()) {
      bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
    }
  }
  return st;
}

void CBSGenerateMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSGenerateMP1::GetBodyStateTransition(float dt,
                                                            CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
  if (cmdMgr.GetCmd(kBSC_Hurled)) {
    return pas::kAS_Hurled;
  }
  if (cmdMgr.GetCmd(kBSC_KnockDown)) {
    return pas::kAS_Fall;
  }
  if (cmdMgr.GetCmd(kBSC_Generate)) {
    return pas::kAS_Generate;
  }
  if (mAllowKnockBack && cmdMgr.GetCmd(kBSC_KnockBack)) {
    return pas::kAS_KnockBack;
  }
  if (GetAllowTransitionToLocomotion() && (bc.IsAnimationOver() || cmdMgr.GetCmd(kBSC_NextState))) {
    return pas::kAS_Locomotion;
  }
  return pas::kAS_Invalid;
}
