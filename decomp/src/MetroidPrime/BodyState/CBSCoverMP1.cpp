#include "MetroidPrime/BodyState/CBSCoverMP1.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"

bool CBSCoverMP1::CanShoot() const { return mState == pas::kCS_Lean; }

static const rstl::string skAlignPositionStart(rstl::string_l("AlignPositionStart"));
static const rstl::string skAlignPositionEnd(rstl::string_l("AlignPositionEnd"));
static const rstl::string skAlignRotationStart(rstl::string_l("AlignRotationStart"));
static const rstl::string skAlignRotationEnd(rstl::string_l("AlignRotationEnd"));

CBSCoverMP1::CBSCoverMP1()
: mState(pas::kCS_Invalid)
, mCoverDirection(pas::kCD_Invalid)
, mNeedsExit(false)
, mCurTime(0.f)
, mAlignVelocity(CVector3f::skZeroVector)
, mAlignAngularVelocity(CAxisAngle::ZeroRotation())
, mAlignPosStartTime(0.f)
, mAlignPosEndTime(0.f)
, mAlignRotTime(0.f) {}

void CBSCoverMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCCoverCmdMP1* cmd =
      static_cast< const CBCCoverCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_Cover));
  mCoverDirection = cmd->GetDirection();
  mState = pas::kCS_IntoCover;
  const CPASAnimParmData parms(pas::kAS_Cover, CPASAnimParm::FromEnum(mState),
                               CPASAnimParm::FromEnum(GetCoverDirection()));

  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());

  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  mNeedsExit = false;
  if (bc.CommandMgr().GetCmd(kBSC_ExitState)) {
    mNeedsExit = true;
  }
  const CUnitVector3f forward = static_cast< const CUnitVector3f& >(CVector3f::skForwardVector);
  const CUnitVector3f direction = static_cast< const CUnitVector3f& >(cmd->GetAlignDirection());
  const CQuaternion orientation =
      CQuaternion::LookAt(forward, direction, CRelAngle::FromRadians(6.2831855f));
  mCurTime = 0.f;
  InitializeAlignment(bc, cmd->GetTarget(), orientation);
}

// From where the animation starts and ends to the velocities that take the body to the cover.
void CBSCoverMP1::InitializeAlignment(CBodyControllerMP1& bc, const CVector3f& position,
                                      const CQuaternion& orientation) {
  CChar* const character = bc.GetOwner().Character();
  if (!character) {
    return;
  }
  character->BuildPose();

  const CCharAnimTime start = bc.GetOwner().GetAnimationData()->GetTimeOfUserEvent(
      kUE_AlignTargetPosStart, CCharAnimTime::Infinity());
  const bool hasStart = start != CCharAnimTime::Infinity();
  const CCharAnimTime end = bc.GetOwner().GetAnimationData()->GetTimeOfUserEvent(
      kUE_AlignTargetPos, CCharAnimTime::Infinity());
  const bool hasEnd = end != CCharAnimTime::Infinity();
  if (hasStart && hasEnd) {
    const CVector3f from =
        character->GetTransform(character->GetNodeId(skAlignPositionStart, NAnim::kAS_Any))
            .GetTranslation();
    const CVector3f to =
        character->GetTransform(character->GetNodeId(skAlignPositionEnd, NAnim::kAS_Any))
            .GetTranslation();
    mAlignVelocity =
        ((position - from) - (to - from)) * FastReciprocalF(end.GetSeconds() - start.GetSeconds());
    mAlignPosStartTime = start.GetSeconds();
    mAlignPosEndTime = end.GetSeconds();
  } else {
    mAlignVelocity = CVector3f::skZeroVector;
    mAlignPosStartTime = 0.f;
    mAlignPosEndTime = 0.f;
  }

  const CCharAnimTime rotated = bc.GetOwner().GetAnimationData()->GetTimeOfUserEvent(
      kUE_AlignTargetRot, CCharAnimTime::Infinity());
  if (rotated != CCharAnimTime::Infinity()) {
    const CQuaternion owner = CQuaternion::FromMatrix(bc.GetOwner().GetTransform());
    const CQuaternion from = CQuaternion::Multiply(
        owner, CQuaternion::FromMatrix(character->GetAbsTransform(
                   character->GetNodeId(skAlignRotationStart, NAnim::kAS_Any))));
    const CQuaternion to = CQuaternion::Multiply(
        owner, CQuaternion::FromMatrix(character->GetAbsTransform(
                   character->GetNodeId(skAlignRotationEnd, NAnim::kAS_Any))));
    const CQuaternion back(from.GetScalar(), -from.GetVector());
    const CQuaternion turn = CQuaternion::Multiply(to, back);
    const CQuaternion wanted = CQuaternion::Multiply(orientation, back);
    const CQuaternion rest =
        CQuaternion::Multiply(wanted, CQuaternion(turn.GetScalar(), -turn.GetVector()));
    mAlignRotTime = rotated.GetSeconds();
    mAlignAngularVelocity = CAxisAngle(CVector3f(
        0.f, CAxisAngle::FromQuaternion(rest).GetY() * FastReciprocalF(mAlignRotTime), 0.f));
  } else {
    mAlignAngularVelocity = CAxisAngle::ZeroRotation();
    mAlignRotTime = 0.f;
  }
}

pas::EAnimationState CBSCoverMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  mCurTime += dt;
  UpdateAlignment(dt, bc, mgr);
  pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    switch (mState) {
    case pas::kCS_Lean:
    case pas::kCS_IntoCover:
      if (bc.IsAnimationOver()) {
        mState = pas::kCS_Cover;
        const CPASAnimParmData parms(pas::kAS_Cover, CPASAnimParm::FromEnum(mState),
                                     CPASAnimParm::FromEnum(GetCoverDirection()));
        bc.LoopBestAnimation(parms, bc.GetOwner().Area()->Random());
      }
      if (bc.CommandMgr().GetCmd(kBSC_ExitState)) {
        mNeedsExit = true;
      }
      break;
    case pas::kCS_Cover: {
      CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
      if (commandMgr.GetTargetVector().IsNonZero()) {
        bc.FaceDirection(mgr, commandMgr.GetTargetVector(), dt);
      }
      if (commandMgr.GetCmd(kBSC_ExitState) || GetNeedsExit()) {
        mNeedsExit = false;
        mState = pas::kCS_OutOfCover;
        const CPASAnimParmData parms(pas::kAS_Cover, CPASAnimParm::FromEnum(mState),
                                     CPASAnimParm::FromEnum(GetCoverDirection()));
        bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());

      } else if (commandMgr.GetCmd(kBSC_LeanFromCover)) {
        mState = pas::kCS_Lean;
        const CPASAnimParmData parms(pas::kAS_Cover, CPASAnimParm::FromEnum(mState),
                                     CPASAnimParm::FromEnum(GetCoverDirection()));
        bc.PlayBestAnimation(parms, bc.GetOwner().Area()->Random());
      }
      break;
    }
    case pas::kCS_OutOfCover:
      if (bc.IsAnimationOver()) {
        mState = pas::kCS_Invalid;
        st = pas::kAS_Locomotion;
      }
      break;
    default:
      break;
    }
  }
  return st;
}

void CBSCoverMP1::UpdateAlignment(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  const bool move = !close_enough(mAlignVelocity, CVector3f::skZeroVector, 0.0001f) &&
                    mCurTime >= mAlignPosStartTime && mCurTime <= mAlignPosEndTime;
  const bool rotate = !small_enough(mAlignAngularVelocity, 0.005f) && mCurTime <= mAlignRotTime;
  if (!move && !rotate) {
    return;
  }
  if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    if (rotate) {
      const CQuaternion turn = CAxisAngle::ToQuaternion(CAxisAngle(mAlignAngularVelocity * dt));
      const CVector3f axis = bc.GetOwner().GetTransform().TransposeRotate(turn.GetVector());
      actor->RotateInOneFrameOR(
          mgr, CQuaternion(turn.GetScalar(), CVector3f(0.f, axis.GetY(), 0.f)).BuildNormalized(),
          dt);
      mAlignVelocity = turn.Transform(mAlignVelocity);
    }
    if (move) {
      actor->MoveInOneFrameWR(mgr, bc.GetOwner().GetTranslation() + mAlignVelocity * dt, dt);
    }
  }
}

void CBSCoverMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSCoverMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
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
  return pas::kAS_Invalid;
}
