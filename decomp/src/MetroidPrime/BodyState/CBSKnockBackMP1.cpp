#include "MetroidPrime/BodyState/CBSKnockBackMP1.hpp"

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

CBSKnockBackMP1::CBSKnockBackMP1()
: mCurTime(0.f)
, mRotateSpeed(0.f)
, mRemTime(0.f)
, mAllowTransitionToLocomotion(true) {}

void CBSKnockBackMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCKnockBackCmdMP1* cmd =
      static_cast< const CBCKnockBackCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_KnockBack));

  CVector3f localDir = bc.GetOwner().GetTransform().TransposeRotate(cmd->GetHitDirection());
  CAbsAngle angle = CAbsAngle::FromRadians(atan2f(localDir.GetZ(), -localDir.GetX()));

  const CPASAnimParmData parms(pas::kAS_KnockBack, CPASAnimParm::FromReal32(angle.AsDegrees()),
                               CPASAnimParm::FromEnum(cmd->GetHitSeverity()));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());

  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  const CPASAnimState* animState = bc.GetAnimData()->GetAnimState(pas::kAS_KnockBack);

  CPASAnimParm parm2(animState->GetAnimParmDataByIndex(best.mIndex, 2));
  if (!parm2.GetBoolValue()) {
    CPASAnimParm parm0(animState->GetAnimParmDataByIndex(best.mIndex, 0));
    float knockdownAngle = parm0.GetReal32Value();
    const float angleDiff = angle.AsRadians() - CRelAngle::FromDegrees(knockdownAngle).AsRadians();
    float delta1 = CAbsAngle::FromRadians(angleDiff).AsRadians();
    float delta2 = CAbsAngle::FromRadians(CRelAngle::FromDegrees(knockdownAngle).AsRadians() -
                                          angle.AsRadians())
                       .AsRadians();
    float minAngle = rstl::min_val(delta1, delta2);
    const float flippedAngle =
        CAbsAngle::FromRadians(angleDiff).AsRadians() > CMath::skPi ? -minAngle : minAngle;
    mRemTime = 0.15f * bc.GetAnimTimeRemaining();
    mRotateSpeed = (mRemTime > __FLT_EPSILON__) ? flippedAngle / mRemTime : flippedAngle;
  } else {
    mRemTime = 0.f;
    mRotateSpeed = 0.f;
  }
  mCurTime = 0.f;
  SetAllowTransitionToLocomotion(cmd->Get_xc());
}

pas::EAnimationState CBSKnockBackMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                 CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    mCurTime += dt;
    if (mRemTime > 0.f) {
      bc.SetDeltaRotation(CQuaternion::YawRotation(CRelAngle::FromRadians(mRotateSpeed * dt)));
      mRemTime -= dt;
    }
  }
  return st;
}

void CBSKnockBackMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSKnockBackMP1::GetBodyStateTransition(float dt,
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
  if (commandMgr.GetCmd(kBSC_KnockBack) &&
      (mCurTime > 0.2f ||
       static_cast< const CBCKnockBackCmdMP1* >(commandMgr.GetCmd(kBSC_KnockBack))->Get_x20())) {
    return pas::kAS_KnockBack;
  }
  if (commandMgr.GetCmd(kBSC_Step)) {
    return pas::kAS_Step;
  }
  if (GetAllowTransitionToLocomotion() && bc.IsAnimationOver()) {
    return pas::kAS_Locomotion;
  }
  return pas::kAS_Invalid;
}
