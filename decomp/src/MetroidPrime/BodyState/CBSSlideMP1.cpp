#include "MetroidPrime/BodyState/CBSSlideMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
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
#include "libm.h"
#include "rstl/pair.hpp"

CBSSlideMP1::CBSSlideMP1()
: mRotateSpeed(0.f) {}

void CBSSlideMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCSlideCmdMP1* cmd =
      static_cast< const CBCSlideCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_Slide));
  const CVector3f localDir = bc.GetOwner().GetTransform().TransposeRotate(cmd->GetSlideDirection());
  const float angle = atan2f(localDir.GetZ(), localDir.GetX());

  const CPASAnimParmData parms(pas::kAS_Slide, CPASAnimParm::FromEnum(cmd->GetSlideType()),
                               CPASAnimParm::FromReal32((angle) * 57.295776f));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());

  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  const float timeRem = bc.GetAnimTimeRemaining();
  if (timeRem > __FLT_EPSILON__) {
    const CPASAnimState* slideState = bc.GetAnimData()->GetAnimState(pas::kAS_Slide);

    CPASAnimParm slideParm = slideState->GetAnimParmDataByIndex(best.mIndex, 1);
    const float animAngle = CRelAngle::FromDegrees(slideParm.GetReal32Value()).AsRadians();
    const float delta1 = CAbsAngle::FromRadians(angle - animAngle).AsRadians();
    float flippedAngle = delta1;
    if (delta1 > CMath::skPi) {
      flippedAngle = delta1 - 6.2831855f;
    }
    mRotateSpeed = flippedAngle / timeRem;
  } else {
    mRotateSpeed = 0.f;
  }
}

pas::EAnimationState CBSSlideMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid && mRotateSpeed != 0.f) {
    bc.SetDeltaRotation(CQuaternion::YawRotation(CRelAngle::FromRadians(dt * mRotateSpeed)));
  }
  return st;
}

void CBSSlideMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSSlideMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& mgr = bc.CommandMgr();

  if (mgr.GetCmd(kBSC_Hurled)) {
    return pas::kAS_Hurled;
  } else if (mgr.GetCmd(kBSC_KnockDown)) {
    return pas::kAS_Fall;
  } else if (mgr.GetCmd(kBSC_LoopHitReaction)) {
    return pas::kAS_LoopReaction;
  } else if (mgr.GetCmd(kBSC_KnockBack)) {
    return pas::kAS_KnockBack;
  } else if (bc.IsAnimationOver()) {
    return pas::kAS_Locomotion;
  } else {
    return pas::kAS_Invalid;
  }
}
