#include "MetroidPrime/BodyState/CBSTurnMP1.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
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

CBSTurnMP1::CBSTurnMP1()
: mRotateSpeed(0.f)
, mDest(0.0f, 0.0f)
, mTurnDir(pas::kTD_Invalid) {}

// Left when positive.
static inline float GetSide(const CBodyControllerMP1& bc, const CVector2f& dest) {
  const CVector3f forward = bc.GetOwner().GetTransform().GetColumn(2);
  return forward.GetX() * dest.GetY() - forward.GetZ() * dest.GetX();
}

void CBSTurnMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CVector3f lookDir = bc.GetOwner().GetTransform().GetColumn(2);
  const CVector2f lookDir2d(lookDir.GetX(), lookDir.GetZ());
  const CVector3f& face = bc.GetCommandMgr().GetFaceVector();
  mDest = CVector2f(face.GetX(), face.GetZ());

  const float deltaAngle = CVector2f::GetAngleDiff(lookDir2d, mDest) * 57.295776f;
  mTurnDir = lookDir2d.GetX() * mDest.GetY() - lookDir2d.GetY() * mDest.GetX() > 0.f
                 ? pas::kTD_Left
                 : pas::kTD_Right;

  const CAnimDataMP1* const animData = bc.GetAnimData();
  const CPASAnimParmData parms(pas::kAS_Turn, CPASAnimParm::FromEnum(mTurnDir),
                               CPASAnimParm::FromReal32(deltaAngle),
                               CPASAnimParm::FromEnum(bc.GetLocomotionType()));
  const CPASSearchResult best =
      animData->FindBestPASAnimation(parms, bc.GetOwner().Area()->Random(), -1);
  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));

  switch (bc.GetTurnMethod()) {
  case CBodyControllerMP1::kTM_RotateBody: {
    const CPASAnimParm parm =
        animData->GetAnimState(pas::kAS_Turn)->GetAnimParmDataByIndex(best.mIndex, 1);
    const float animAngle = parm.GetReal32Value();
    mRotateSpeed = CRelAngle::FromDegrees(mTurnDir == pas::kTD_Left ? animAngle - deltaAngle
                                                                    : deltaAngle - animAngle)
                       .AsRadians();
    const float timeRem = bc.GetAnimTimeRemaining();
    mRotateSpeed = timeRem > 0.f ? mRotateSpeed / timeRem : mRotateSpeed;
    break;
  }
  case CBodyControllerMP1::kTM_ScaleAnimation: {
    CCoordsNoScale storage;
    if (const CCoordsNoScale* movement =
            bc.GetAnimData()->GetChar()->GetAverageMovement(best.second, &storage)) {
      const float angle = GetTurnAngle(bc, CVector3f(mDest.GetX(), 0.f, mDest.GetY())) * 57.295776f;
      const CTransform4f& xf = bc.GetOwner().GetTransform();
      const CVector3f forward = xf.GetColumn(2);
      const CVector3f turned =
          CQuaternion::Multiply(CQuaternion::FromMatrix(xf), movement->GetRotation())
              .Transform(CVector3f::skForwardVector);
      const float diff = CVector3f::GetAngleDiff(forward, turned);
      const float animAngle = (angle >= 0.f ? diff : -diff) * 57.295776f;
      bc.GetOwner().SetAnimRotationScale(
          close_enough(animAngle, 0.f) ? 1.f : (angle - animAngle) / animAngle + 1.f);
    }
    break;
  }
  }
}

// To a direction, in the plane it stands on.
float CBSTurnMP1::GetTurnAngle(const CBodyControllerMP1& bc, const CVector3f& dir) const {
  const CUnitVector3f up(bc.GetOwner().GetTransform().GetColumn(1));
  const CVector3f flat =
      CPlane(up, CVector3f::Dot(up, CVector3f::skZeroVector)).GetClosestPoint(dir);
  if (!flat.IsNormalizable()) {
    return 0.f;
  }
  const CVector3f forward = bc.GetOwner().GetTransform().GetColumn(2);
  const float angle = CVector3f::GetAngleDiff(flat, forward);
  return CVector3f::Dot(bc.GetOwner().GetTransform().GetColumn(0), flat) >= 0.f ? angle : -angle;
}

pas::EAnimationState CBSTurnMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid && bc.GetTurnMethod() == CBodyControllerMP1::kTM_RotateBody) {
    bc.SetDeltaRotation(CQuaternion::YawRotation(CRelAngle::FromRadians(mRotateSpeed * dt)));
  }
  return st;
}

void CBSTurnMP1::Shutdown(CBodyControllerMP1& bc) {
  if (bc.GetTurnMethod() == CBodyControllerMP1::kTM_ScaleAnimation) {
    bc.GetOwner().SetAnimRotationScale(1.f);
  }
}

bool CBSTurnMP1::FacingDest(CBodyControllerMP1& bc) const {
  if (bc.GetTurnMethod() != CBodyControllerMP1::kTM_RotateBody) {
    return false;
  }
  if (mTurnDir == pas::kTD_Left) {
    return GetSide(bc, mDest) < 0.f;
  }
  return GetSide(bc, mDest) > 0.f;
}

pas::EAnimationState CBSTurnMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) {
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
  if (cmdMgr.GetCmd(kBSC_Generate)) {
    return pas::kAS_Generate;
  }
  if (cmdMgr.GetCmd(kBSC_MeleeAttack)) {
    return pas::kAS_MeleeAttack;
  }
  if (cmdMgr.GetCmd(kBSC_ProjectileAttack)) {
    return pas::kAS_ProjectileAttack;
  }
  if (cmdMgr.GetCmd(kBSC_LoopAttack)) {
    return pas::kAS_LoopAttack;
  }
  if (cmdMgr.GetCmd(kBSC_LoopReaction)) {
    return pas::kAS_LoopReaction;
  }
  if (cmdMgr.GetCmd(kBSC_Jump)) {
    return pas::kAS_Jump;
  }
  if (cmdMgr.GetCmd(kBSC_Step)) {
    return pas::kAS_Step;
  }
  if (cmdMgr.GetCmd(kBSC_Scripted)) {
    return pas::kAS_Scripted;
  }
  if (bc.IsAnimationOver() || FacingDest(bc) || cmdMgr.GetMoveVector().IsNonZero()) {
    return pas::kAS_Locomotion;
  }
  return pas::kAS_Invalid;
}

CBSFlyerTurnMP1::CBSFlyerTurnMP1() {}

void CBSFlyerTurnMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  if (bc.GetAnimData()->GetAnimState(pas::kAS_Turn)->GetNumAnims() != 0) {
    CBSTurnMP1::Start(bc, mgr);
  } else {
    const CVector3f& face = bc.GetCommandMgr().GetFaceVector();
    mDest = CVector2f(face.GetX(), face.GetZ());
    mTurnDir = GetSide(bc, mDest) > 0.f ? pas::kTD_Left : pas::kTD_Right;

    const CPASAnimParmData parms(pas::kAS_Locomotion, CPASAnimParm::FromEnum(0),
                                 CPASAnimParm::FromEnum(bc.GetLocomotionType()));

    const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
    if (best.second != bc.GetCurrentAnimId()) {
      bc.SetCurrentAnimation(
          CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_Yes, false));
    }
  }
}

pas::EAnimationState CBSFlyerTurnMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                 CStateManager& mgr) {
  pas::EAnimationState st;
  if (bc.GetAnimData()->GetAnimState(pas::kAS_Turn)->GetNumAnims() != 0) {
    st = CBSTurnMP1::UpdateBody(dt, bc, mgr);
  } else {
    st = GetBodyStateTransition(dt, bc);
    if (st == pas::kAS_Invalid) {
      CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
      CVector3f faceVec = cmdMgr.GetFaceVector();
      if (faceVec.IsNonZero()) {
        mDest = CVector2f(faceVec.GetX(), faceVec.GetZ());
        mTurnDir = GetSide(bc, mDest) > 0.f ? pas::kTD_Left : pas::kTD_Right;
      }
      bc.FaceDirection(mgr, CVector3f(mDest.GetX(), 0.f, mDest.GetY()), dt);
    }
  }
  return st;
}
