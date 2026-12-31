#include "MetroidPrime/BodyState/CBSFallMP1.hpp"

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
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"
#include "rstl/pair.hpp"

CBSFallMP1::CBSFallMP1()
: mRotateSpeed(0.f)
, mRemTime(0.f)
, mFallState(pas::kFS_Invalid) {}

void CBSFallMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCKnockDownCmdMP1* cmd =
      static_cast< const CBCKnockDownCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_KnockDown));
  CVector3f localDir = bc.GetOwner().GetTransform().TransposeRotate(cmd->GetHitDirection());
  CAbsAngle angle = CAbsAngle::FromRadians(atan2f(localDir.GetZ(), -localDir.GetX()));

  const CPASAnimParmData parms(pas::kAS_Fall, CPASAnimParm::FromReal32(angle.AsDegrees()),
                               CPASAnimParm::FromEnum(cmd->GetHitSeverity()));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));

  if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(bc.GetOwner())) {
    actor->SetMovementType(mgr, CPhysicsActorMP1::kMT_OffGround);
  }

  const CPASAnimState* knockdownState = bc.GetAnimData()->GetAnimState(pas::kAS_Fall);
  CPASAnimParm knockdownParm2(knockdownState->GetAnimParmDataByIndex(best.mIndex, 2));
  if (!knockdownParm2.GetBoolValue()) {
    CPASAnimParm knockdownParm0(knockdownState->GetAnimParmDataByIndex(best.mIndex, 0));
    float knockdownAngle = knockdownParm0.GetReal32Value();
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

  CPASAnimParm knockdownParm3(knockdownState->GetAnimParmDataByIndex(best.mIndex, 3));
  mFallState = pas::EFallState(knockdownParm3.GetEnumValue());
}

pas::EAnimationState CBSFallMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid && mRemTime > 0.f) {
    bc.SetDeltaRotation(CQuaternion::YawRotation(CRelAngle::FromRadians(mRotateSpeed * dt)));
    mRemTime -= dt;
  }
  return st;
}

void CBSFallMP1::Shutdown(CBodyControllerMP1& bc) { bc.SetFallState(mFallState); }

pas::EAnimationState CBSFallMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  if (bc.IsAnimationOver()) {
    return pas::kAS_LieOnGround;
  }
  return pas::kAS_Invalid;
}
