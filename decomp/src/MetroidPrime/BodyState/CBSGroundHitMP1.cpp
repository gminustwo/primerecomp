#include "MetroidPrime/BodyState/CBSGroundHitMP1.hpp"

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

CBSGroundHitMP1::CBSGroundHitMP1()
: mRotateSpeed(0.f)
, mRemTime(0.f)
, mFallState(pas::kFS_Invalid) {}

void CBSGroundHitMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCKnockBackCmdMP1* cmd =
      static_cast< const CBCKnockBackCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_KnockBack));

  CVector3f localDir = bc.GetOwner().GetTransform().TransposeRotate(cmd->GetHitDirection());
  CAbsAngle angle = CAbsAngle::FromRadians(atan2f(localDir.GetZ(), -localDir.GetX()));

  int fallState = bc.GetFallState();

  const CPASAnimParmData parms(pas::kAS_GroundHit, CPASAnimParm::FromEnum(fallState),
                               CPASAnimParm::FromReal32(angle.AsDegrees()));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));

  const CPASAnimState* animState = bc.GetAnimData()->GetAnimState(pas::kAS_GroundHit);
  CPASAnimParm parm2(animState->GetAnimParmDataByIndex(best.mIndex, 2));
  if (!parm2.GetBoolValue()) {
    CPASAnimParm parm1(animState->GetAnimParmDataByIndex(best.mIndex, 1));
    float knockdownAngle = parm1.GetReal32Value();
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
  CPASAnimParm parm3(animState->GetAnimParmDataByIndex(best.mIndex, 3));
  mFallState = pas::EFallState(parm3.GetEnumValue());
}

pas::EAnimationState CBSGroundHitMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                 CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid && mRemTime > 0.f) {
    bc.SetDeltaRotation(CQuaternion::YawRotation(CRelAngle::FromRadians(mRotateSpeed * dt)));
    mRemTime -= dt;
  }
  return st;
}

void CBSGroundHitMP1::Shutdown(CBodyControllerMP1& bc) { bc.SetFallState(mFallState); }

pas::EAnimationState CBSGroundHitMP1::GetBodyStateTransition(float dt,
                                                             CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
  if (bc.IsAnimationOver()) {
    if (cmdMgr.GetCmd(kBSC_Die)) {
      return pas::kAS_Death;
    }
    return pas::kAS_LieOnGround;
  }
  return pas::kAS_Invalid;
}
