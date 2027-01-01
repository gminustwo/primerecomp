#include "MetroidPrime/CAnimCtrlState_ParkourJump.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/NJumpUtils.hpp"

using namespace NAnimationController;

CAnimCtrlState_ParkourJump::CParkourJumpAnimationInfo::CParkourJumpAnimationInfo(
    const CAnimationInfo& groundLaunch, const CAnimationInfo& groundToWallArc, const CAnimationInfo& groundToWallLoop,
    const CAnimationInfo& wallLand, const CAnimationInfo& wallLaunch, const CAnimationInfo& wallToGroundArc,
    const CAnimationInfo& wallToGroundLoop, const CAnimationInfo& groundLand, const CAnimationInfo& wallToWallArc,
    const CAnimationInfo& wallToWallLoop, const CAnimationInfo& wallToWallInitialLaunch,
    const CAnimationInfo& wallToWallRepeatLaunch, const CAnimationInfo& wallToWallLand)
: mGroundLaunch(groundLaunch)
, mGroundToWallArc(groundToWallArc)
, mGroundToWallLoop(groundToWallLoop)
, mWallLand(wallLand)
, mWallLaunch(wallLaunch)
, mWallToGroundArc(wallToGroundArc)
, mWallToGroundLoop(wallToGroundLoop)
, mGroundLand(groundLand)
, mWallToWallArc(wallToWallArc)
, mWallToWallLoop(wallToWallLoop)
, mWallToWallInitialLaunch(wallToWallInitialLaunch)
, mWallToWallRepeatLaunch(wallToWallRepeatLaunch)
, mWallToWallLand(wallToWallLand) {}

const CAnimationInfo& CAnimCtrlState_ParkourJump::CParkourJumpAnimationInfo::GetAnimationInfoForJumpState(
    EParkourJumpState state) const {
  switch (state) {
  case kPJS_GroundLaunch:
    return mGroundLaunch;
  case kPJS_GroundToWallArc:
    return mGroundToWallArc;
  case kPJS_WallLand:
    return mWallLand;
  case kPJS_WallLaunch:
    return mWallLaunch;
  case kPJS_WallToGroundArc:
    return mWallToGroundArc;
  case kPJS_WallToGroundLoop:
    return mWallToGroundLoop;
  case kPJS_GroundLand:
    return mGroundLand;
  case kPJS_WallToWallArc:
    return mWallToWallArc;
  case kPJS_WallToWallLoop:
    return mWallToWallLoop;
  case kPJS_WallToWallInitialLaunch:
    return mWallToWallInitialLaunch;
  case kPJS_WallToWallRepeatLaunch:
    return mWallToWallRepeatLaunch;
  case kPJS_WallToWallLand:
    return mWallToWallLand;
  case kPJS_GroundToWallLoop:
  default:
    return mGroundToWallLoop;
  }
}

CAnimCtrlState_ParkourJump::CUpdateParameters::CUpdateParameters(CAnimationController& controller,
                                                                 const CParkourJumpAnimationInfo& info)
: mController(controller), mInfo(info) {}

CAnimCtrlState_ParkourJump::CParkourJumpAnimationInfo::CParkourJumpAnimationInfo(
    const CParkourJumpAnimationInfo& other) = default;

CAnimCtrlState_ParkourJump::CParkourJumpData::CParkourJumpData(TUniqueId target, const CJumpParameters& parameters,
                                                               float wallToWallHeight, bool exit)
: mTarget(target), mParameters(parameters), mWallToWallHeight(wallToWallHeight), mExit(exit) {}

void CAnimCtrlState_ParkourJump::CParkourJumpData::UpdateIdAndExitFlag(TUniqueId target, bool exit) {
  mTarget = target;
  mExit = exit;
}

void CAnimCtrlState_ParkourJump::Reset() { mRequest.clear(); }

void CAnimCtrlState_ParkourJump::Update(CStateManager& mgr, EFSMStateMsg msg, CUpdateParameters& parameters,
                                        float dt) {
  CAnimationController& controller = parameters.mController;
  switch (msg) {
  case kFSM_Activate:
    Update_EnterState(mgr, parameters, controller);
    break;
  case kFSM_Update:
    switch (mState) {
    case kPJS_GroundLaunch:
      if (controller.IsAnimOver()) {
        TakeOff(mgr, parameters, mCurrent.mParameters, kPJS_GroundToWallArc);
      } else {
        const CVector3f& position = controller.GetEntity().Placement().mTranslation;
        const rstl::optional_object< CVector3f > target = GetTargetPosition(mgr);
        if (target.valid()) {
          mDirection = *target - position;
          controller.FaceDirection(mgr, mDirection, dt, dt);
        }
      }
      break;
    case kPJS_GroundToWallArc:
      CheckForWallLand(mgr, parameters, kPJS_GroundToWallArc);
      if (controller.IsAnimOver()) {
        PlayGroundToWallLoopAnimations(mgr, parameters);
      }
      break;
    case kPJS_GroundToWallLoop:
      if (!CheckForWallLand(mgr, parameters, kPJS_GroundToWallLoop)) {
        CheckForLand(mgr, controller, parameters);
      }
      break;
    case kPJS_WallLand:
      if (controller.IsAnimOver()) {
        AdvanceTarget(mgr);
        if (mCurrent.mExit) {
          PlayWallLaunchAnimations(mgr, parameters);
        } else {
          CalculateNextJumpDirection(mgr, controller.GetEntity().Placement().mTransform);
          PlayWallToWallInitialLaunchAnimations(mgr, parameters);
        }
      }
      break;
    case kPJS_WallLaunch:
      if (controller.IsAnimOver()) {
        const rstl::optional_object< CVector3f > target = GetTargetPosition(mgr);
        if (target.valid()) {
          mDirection = *target - controller.GetEntity().Placement().mTranslation;
          controller.FaceDirection(mgr, mDirection, dt, dt);
          TakeOff(mgr, parameters, mCurrent.mParameters, kPJS_WallToGroundArc);
        } else {
          ForceLand(mgr, controller);
        }
      }
      break;
    case kPJS_WallToGroundArc:
      controller.FaceDirection(mgr, mDirection, dt, dt);
      if (controller.IsAnimOver()) {
        PlayWallToGroundLoopAnimations(mgr, parameters);
      }
      break;
    case kPJS_WallToGroundLoop:
      CheckForLand(mgr, controller, parameters);
      break;
    case kPJS_GroundLand:
      if (controller.IsAnimOver()) {
        mState = kPJS_Over;
      }
      break;
    case kPJS_WallToWallArc:
      controller.FaceDirection(mgr, mDirection, dt, dt);
      CheckForWallLand(mgr, parameters, mState);
      break;
    case kPJS_WallToWallLoop:
      if (!CheckForWallLand(mgr, parameters, kPJS_WallToWallLoop)) {
        CheckForLand(mgr, controller, parameters);
      }
      break;
    case kPJS_WallToWallInitialLaunch:
    case kPJS_WallToWallRepeatLaunch:
      if (controller.IsAnimOver()) {
        const rstl::optional_object< CVector3f > target = GetTargetPosition(mgr);
        if (target.valid()) {
          mDirection = *target - controller.GetEntity().Placement().mTranslation;
          controller.FaceDirection(mgr, mDirection, dt, dt);
          CalculateNextJumpDirection(mgr, controller.GetEntity().Placement().mTransform);
          CJumpParameters jump(mCurrent.mParameters);
          jump.mHeight = mCurrent.mWallToWallHeight;
          TakeOff(mgr, parameters, jump, kPJS_WallToWallArc);
        } else {
          ForceLand(mgr, controller);
        }
      }
      break;
    case kPJS_WallToWallLand:
      if (controller.IsAnimOver()) {
        AdvanceTarget(mgr);
        if (mCurrent.mExit) {
          PlayWallLaunchAnimations(mgr, parameters);
        } else {
          CalculateNextJumpDirection(mgr, controller.GetEntity().Placement().mTransform);
          PlayWallToWallRepeatLaunchAnimations(mgr, parameters);
        }
      }
      break;
    default:
      break;
    }
    break;
  case kFSM_Deactivate:
    if (mState != kPJS_Over) {
      ExitJumpStateImmediately(mgr, controller);
    }
    break;
  }
}

void CAnimCtrlState_ParkourJump::Update_EnterState(CStateManager& mgr, CUpdateParameters& parameters,
                                                   CAnimationController& controller) {
  if (mRequest.valid()) {
    mCurrent = *mRequest;
    mRequest.clear();
    mWasOnGround = IsOnGround(mgr, controller);
    controller.ResetBreakLoop();
    CalculateNextJumpDirection(mgr, controller.GetEntity().Placement().mTransform);
    PlayGroundLaunchAnimations(mgr, parameters);
  } else {
    mState = kPJS_Over;
  }
}

void CAnimCtrlState_ParkourJump::TakeOff(CStateManager& mgr, CUpdateParameters& parameters,
                                         const CJumpParameters& jump, EParkourJumpState state) {
  if (CDynamicActorCollisionGOC* collision =
          CDynamicActorCollisionGOC::CastToPtr(parameters.mController.GetPhysics())) {
    if (CPhysicsObject* object = collision->PhysicsObject(mgr)) {
      switch (jump.mMethod) {
      case CJumpParameters::kM_Default:
      case CJumpParameters::kM_Height:
      case CJumpParameters::kM_HeightAndTime: {
        const rstl::optional_object< CVector3f > target = GetTargetPosition(mgr);
        if (target.valid()) {
          const CJumpCalculations calculations(jump, object->GetState().GetTranslation(), *target);
          object->State().SetVelocity(calculations.mVelocity);
          object->State().SetConstantForce(object->GetState().GetMass() * calculations.mGravity *
                                           CVector3f::skDownVector);
        }
        break;
      }
      default:
        break;
      }
      mLaunchVelocity = object->GetState().GetVelocity();
      collision->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
    }
  }
  switch (state) {
  case kPJS_GroundToWallArc:
    PlayGroundToWallArcAnimations(mgr, parameters);
    break;
  case kPJS_WallToGroundArc:
    PlayWallToGroundArcAnimations(mgr, parameters);
    break;
  case kPJS_WallToWallArc:
    PlayWallToWallArcAnimations(mgr, parameters);
    break;
  default:
    break;
  }
}

rstl::optional_object< CVector3f > CAnimCtrlState_ParkourJump::GetTargetPosition(const CStateManager& mgr) const {
  rstl::optional_object< CVector3f > position;
  if (const CGameObjectComponent* target = mgr.GetObjectManager().GetComponentById(mCurrent.mTarget)) {
    if (const CEntityGOC* entity = target->EntityGOC()) {
      position = entity->Placement().mTranslation;
    }
  }
  return position;
}

bool CAnimCtrlState_ParkourJump::CheckForWallLand(CStateManager& mgr, CUpdateParameters& parameters,
                                                  EParkourJumpState state) {
  if (!IsOnWall(mgr, parameters.mController)) {
    return false;
  }
  if (CDynamicActorCollisionGOC* collision =
          CDynamicActorCollisionGOC::CastToPtr(parameters.mController.GetPhysics())) {
    if (CPhysicsObject* object = collision->PhysicsObject(mgr)) {
      object->Stop();
      object->State().SetConstantForce(CVector3f::skZeroVector);
    }
  }
  if (state == kPJS_WallToWallArc || state == kPJS_WallToWallLoop) {
    PlayWallToWallLandAnimations(mgr, parameters);
  } else {
    PlayWallLandAnimations(mgr, parameters);
  }
  return true;
}

void CAnimCtrlState_ParkourJump::PlayGroundToWallLoopAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_GroundToWallLoop;
  PlayAnimationsForJumpState(mgr, parameters, kPJS_GroundToWallLoop);
}

bool CAnimCtrlState_ParkourJump::CheckForLand(CStateManager& mgr, CAnimationController& controller,
                                              CUpdateParameters& parameters) {
  if (IsOnGround(mgr, parameters.mController)) {
    PlayGroundLandAnimations(mgr, parameters);
    return true;
  }
  return false;
}

void CAnimCtrlState_ParkourJump::AdvanceTarget(CStateManager& mgr) {
  if (mGetNextPoint) {
    TUniqueId target = kInvalidUniqueId;
    bool exit = false;
    mGetNextPoint(mgr, target, exit);
    mCurrent.UpdateIdAndExitFlag(target, exit);
  }
}

void CAnimCtrlState_ParkourJump::PlayWallLaunchAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_WallLaunch;
  SetGridParamsForWallLaunch(parameters.mController);
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallLaunch);
}

void CAnimCtrlState_ParkourJump::CalculateNextJumpDirection(const CStateManager& mgr, const CTransform4f& xf) {
  const rstl::optional_object< CTransform4f > target = GetTargetTransform(mgr);
  if (target.valid()) {
    mJumpDirection = CVector3f::Dot(target->GetColumn(2), xf.GetColumn(0)) > 0.f ? kJD_2 : kJD_1;
  } else {
    mJumpDirection = kJD_2;
  }
}

void CAnimCtrlState_ParkourJump::PlayWallToWallInitialLaunchAnimations(CStateManager& mgr,
                                                                       CUpdateParameters& parameters) {
  mState = kPJS_WallToWallInitialLaunch;
  SetGridParamsForWallLaunch(parameters.mController);
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallToWallInitialLaunch);
}

void CAnimCtrlState_ParkourJump::ForceLand(CStateManager& mgr, CAnimationController& controller) {
  ExitJumpStateImmediately(mgr, controller);
}

void CAnimCtrlState_ParkourJump::PlayWallToGroundLoopAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_WallToGroundLoop;
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallToGroundLoop);
}

void CAnimCtrlState_ParkourJump::PlayWallToWallRepeatLaunchAnimations(CStateManager& mgr,
                                                                      CUpdateParameters& parameters) {
  mState = kPJS_WallToWallRepeatLaunch;
  SetGridParamsForWallLaunch(parameters.mController);
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallToWallRepeatLaunch);
}

bool CAnimCtrlState_ParkourJump::IsOnGround(const CStateManager& mgr, const CAnimationController& controller) const {
  return NJumpUtils::IsOnGround(mgr, controller);
}

bool CAnimCtrlState_ParkourJump::IsOnWall(const CStateManager& mgr, const CAnimationController& controller) const {
  return NJumpUtils::IsOnWall(mgr, controller);
}

void CAnimCtrlState_ParkourJump::ConnectParkourPointCallback(const TParkourPointCallback& callback) {
  mGetNextPoint = callback;
}

void CAnimCtrlState_ParkourJump::PlayGroundLaunchAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_GroundLaunch;
  PlayAnimationsForJumpState(mgr, parameters, kPJS_GroundLaunch);
}

bool CAnimCtrlState_ParkourJump::PlayAnimationsForJumpState(CStateManager& mgr, CUpdateParameters& parameters,
                                                            EParkourJumpState state) {
  const ELoopAnimation loop =
      state == kPJS_WallToWallLoop || state == kPJS_GroundToWallLoop || state == kPJS_WallToGroundLoop ? kLA_Yes
                                                                                                       : kLA_No;
  return PlayAnimation(mgr, parameters.mController, parameters.mInfo.GetAnimationInfoForJumpState(state), loop, state,
                       parameters.mController.GetGridParameters());
}

bool CAnimCtrlState_ParkourJump::PlayGroundToWallArcAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  if (PlayAnimationsForJumpState(mgr, parameters, kPJS_GroundToWallArc)) {
    mState = kPJS_GroundToWallArc;
    return true;
  }
  return false;
}

void CAnimCtrlState_ParkourJump::PlayWallLandAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_WallLand;
  SetGridParamsForWallLand(mgr, parameters.mController);
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallLand);
}

void CAnimCtrlState_ParkourJump::SetGridParamsForWallLand(const CStateManager& mgr,
                                                          CAnimationController& controller) {
  const CVector3f& position = controller.GetEntity().Placement().mTranslation;
  const rstl::optional_object< CTransform4f > target = GetTargetTransform(mgr);
  if (target.valid()) {
    const CVector2f fromTarget(position.GetX() - target->Get(0, 3), position.GetZ() - target->Get(2, 3));
    const CVector2f forward(target->Get(0, 2), target->Get(2, 2));
    mGridAngle = CRelAngle::FromRadians(__builtin_fabsf(CVector2f::GetAngleDiff(fromTarget, forward))).AsDegrees();
    controller.SetGridParameters(CVector2f(mGridAngle, 0.f));
  }
}

void CAnimCtrlState_ParkourJump::SetGridParamsForWallLaunch(CAnimationController& controller) {
  controller.SetGridParameters(CVector2f(mGridAngle, 0.f));
}

bool CAnimCtrlState_ParkourJump::PlayWallToGroundArcAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  if (PlayAnimationsForJumpState(mgr, parameters, kPJS_WallToGroundArc)) {
    mState = kPJS_WallToGroundArc;
    return true;
  }
  return false;
}

void CAnimCtrlState_ParkourJump::PlayGroundLandAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_GroundLand;
  PlayAnimationsForJumpState(mgr, parameters, kPJS_GroundLand);
}

void CAnimCtrlState_ParkourJump::PlayWallToWallArcAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_WallToWallArc;
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallToWallArc);
}

void CAnimCtrlState_ParkourJump::PlayWallToWallLoopAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_WallToWallLoop;
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallToWallLoop);
}

void CAnimCtrlState_ParkourJump::PlayWallToWallLandAnimations(CStateManager& mgr, CUpdateParameters& parameters) {
  mState = kPJS_WallToWallLand;
  PlayAnimationsForJumpState(mgr, parameters, kPJS_WallToWallLand);
}

bool CAnimCtrlState_ParkourJump::PlayAnimation(CStateManager& mgr, CAnimationController& controller,
                                               const CAnimationInfo& info, ELoopAnimation loop,
                                               EParkourJumpState state, const CVector2f& gridParameters) {
  const int anim = controller.ResolveAnimationIdFromInfo(mgr, info).second;
  if (anim == -1) {
    return false;
  }
  CAnimPlaybackParms parms = GetAnimPlaybackParmsForJumpState(anim, state);
  parms.SetGridParameters(controller.SelectGridParameters(gridParameters));
  controller.SetCurrentAnimation(CAnimationController::SAnimationParameters(parms, loop, info.GetMirroring()));
  return true;
}

CAnimPlaybackParms CAnimCtrlState_ParkourJump::GetAnimPlaybackParmsForJumpState(int anim, EParkourJumpState state) {
  return CAnimPlaybackParms(anim, rstl::optional_object< CVector2f >());
}

void CAnimCtrlState_ParkourJump::ExitJumpStateImmediately(CStateManager& mgr, CAnimationController& controller) {
  if (mRestoreGravity) {
    mRestoreGravity = false;
    mState = kPJS_Over;
    if (CDynamicActorCollisionGOC* collision = CDynamicActorCollisionGOC::CastToPtr(controller.GetPhysics())) {
      if (CPhysicsObject* object = collision->PhysicsObject(mgr)) {
        object->State().SetConstantForce(object->GetState().GetMass() * mCurrent.mParameters.mGravity *
                                         CVector3f::skDownVector);
      }
    }
    mRestoreGravity = true;
  }
}

rstl::optional_object< CTransform4f >
CAnimCtrlState_ParkourJump::GetTargetTransform(const CStateManager& mgr) const {
  rstl::optional_object< CTransform4f > xf;
  if (const CGameObjectComponent* target = mgr.GetObjectManager().GetComponentById(mCurrent.mTarget)) {
    if (const CEntityGOC* entity = target->EntityGOC()) {
      xf = entity->Placement().mTransform;
    }
  }
  return xf;
}
