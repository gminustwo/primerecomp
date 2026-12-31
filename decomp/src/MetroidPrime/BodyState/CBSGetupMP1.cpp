#include "MetroidPrime/BodyState/CBSGetupMP1.hpp"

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

CBSGetupMP1::CBSGetupMP1()
: mFallState(pas::kFS_Invalid) {}

void CBSGetupMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCGetupCmdMP1* cmd =
      static_cast< const CBCGetupCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_Getup));
  int fallState = bc.GetFallState();

  const CPASAnimParmData parms(pas::kAS_Getup, CPASAnimParm::FromEnum(fallState),
                               CPASAnimParm::FromEnum(cmd->GetGetupType()));

  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  if (best.first > __FLT_EPSILON__) {
    int f = best.second;
    if (best.second != bc.GetCurrentAnimId()) {
      bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(f, CAnimPlaybackParmsMP1::kL_No, false));
    }
    CPASAnimParm animParm =
        bc.GetAnimData()->GetAnimState(pas::kAS_Getup)->GetAnimParmDataByIndex(best.mIndex, 2);
    mFallState = pas::EFallState(animParm.GetEnumValue());
  } else {
    mFallState = pas::kFS_Zero;
  }
}

pas::EAnimationState CBSGetupMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  return GetBodyStateTransition(dt, bc);
}

void CBSGetupMP1::Shutdown(CBodyControllerMP1& bc) { bc.SetFallState(mFallState); }

pas::EAnimationState CBSGetupMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
  if (commandMgr.GetCmd(kBSC_Hurled)) {
    return pas::kAS_Hurled;
  }
  if (commandMgr.GetCmd(kBSC_KnockDown)) {
    return pas::kAS_Fall;
  }
  if (bc.IsAnimationOver()) {
    if (mFallState == pas::kFS_Zero) {
      return pas::kAS_Locomotion;
    }
    return pas::kAS_Getup;
  }
  return pas::kAS_Invalid;
}
