#include "MetroidPrime/BodyState/CBSScriptedMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"

int CBCScriptedCmdMP1::GetAnimId(const CAnimDataMP1& anim) {
  if (!mAnimId.valid()) {
    mAnimId = anim.GetAnimIdByName(CStringHashedCase(mAnimName));
  }
  return *mAnimId;
}

CBSScriptedMP1::CBSScriptedMP1()
: mLoopAnim(false)
, mTimedLoop(false)
, mRemTime(0.f) {}

void CBSScriptedMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  CBCScriptedCmdMP1* cmd = static_cast< CBCScriptedCmdMP1* >(bc.CommandMgr().Cmd(kBSC_Scripted));
  mLoopAnim = cmd->IsLooped();
  mTimedLoop = cmd->GetUseLoopDuration();
  mRemTime = cmd->GetLoopDuration();
  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(
      cmd->GetAnimId(*bc.GetAnimData()),
      cmd->IsLooped() ? CAnimPlaybackParmsMP1::kL_Yes : CAnimPlaybackParmsMP1::kL_No, false));
}

pas::EAnimationState CBSScriptedMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                CStateManager& mgr) {
  pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
    if (commandMgr.GetTargetVector().IsNonZero()) {
      bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
    }
    if (mLoopAnim && mTimedLoop) {
      mRemTime -= dt;
      if (mRemTime <= 0.f) {
        st = pas::kAS_Locomotion;
      }
    }
  }
  return st;
}

void CBSScriptedMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSScriptedMP1::GetBodyStateTransition(float dt,
                                                            CBodyControllerMP1& bc) const {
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
  if (commandMgr.GetCmd(kBSC_Scripted)) {
    return pas::kAS_Scripted;
  }
  if (mLoopAnim) {
    if (commandMgr.GetCmd(kBSC_ExitState)) {
      return pas::kAS_Locomotion;
    }
  } else if (bc.IsAnimationOver()) {
    return pas::kAS_Locomotion;
  }
  return pas::kAS_Invalid;
}
