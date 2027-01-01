#include "MetroidPrime/CAnimCtrlState_Jump.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/NJumpUtils.hpp"

using namespace NAnimationController;

CAnimCtrlState_Jump::CJumpAnimationInfo::CJumpAnimationInfo(const CAnimationInfo& launch, const CAnimationInfo& arc,
                                                            const CAnimationInfo& loop, const CAnimationInfo& land)
: mLaunch(launch), mArc(arc), mLoop(loop), mLand(land) {}

const CAnimationInfo&
CAnimCtrlState_Jump::CJumpAnimationInfo::GetAnimationInfoForJumpState(EJumpState state) const {
  switch (state) {
  case kJS_Launch:
    return mLaunch;
  case kJS_Arc:
    return mArc;
  case kJS_Land:
    return mLand;
  case kJS_Loop:
  default:
    return mLoop;
  }
}

CAnimCtrlState_Jump::CRotationProperties::CRotationProperties(bool launch, bool arc, bool loop, bool land)
: mLaunch(launch), mArc(arc), mLoop(loop), mLand(land) {}

CAnimCtrlState_Jump::CParameters::CParameters(CAnimationController& controller, const CJumpAnimationInfo& info,
                                              const CRotationProperties& rotation)
: mController(controller), mInfo(info), mRotation(rotation) {}

CAnimCtrlState_Jump::CJumpAnimationInfo::CJumpAnimationInfo(const CJumpAnimationInfo& other) = default;

void CAnimCtrlState_Jump::CParameters::AddSlaveInfo(const CJumpAnimationInfo& info,
                                                    const rstl::vector< CAnimationController* >& slaves) {
  mSlaveInfo.assign(CJumpAnimationInfo(info));
  mSlaves = slaves;
}

CAnimCtrlState_Jump::CJumpData::CJumpData(const CVector3f& target, const CJumpParameters& parameters,
                                          EJumpState state, uint flags)
: mTarget(target), mParameters(parameters), mState(state), mFlags(flags) {}

CAnimCtrlState_Jump::CAnimCtrlState_Jump()
: mState(kJS_None)
, mCurrent(CVector3f::skZeroVector, CJumpParameters(), kJS_Launch, kJF_TakeOff)
, mLaunchVelocity(CVector3f::skZeroVector)
, mArcTime(2.f)
, mScaleArcTime(false)
, mWasOnGround(false) {}

void CAnimCtrlState_Jump::Reset() { mRequest.clear(); }

void CAnimCtrlState_Jump::SetPaused(bool paused) {
  if (paused) {
    if (mState != kJS_Paused) {
      mStateBeforePause = mState;
      mState = kJS_Paused;
    }
  } else if (mState == kJS_Paused) {
    mState = mStateBeforePause;
  }
}

rstl::single_ptr< ISlot >
CAnimCtrlState_Jump::ConnectOnLaunchSignal(const TFunctorR< void, CStateManager& >& callback) {
  return mLaunchSignal.Connect(callback);
}

void CAnimCtrlState_Jump::Update_EnterState(CStateManager& mgr, CParameters& parameters,
                                            CAnimationController& controller) {
  if (!mRequest.valid()) {
    // It only falls.
    mRequest = CJumpData(controller.GetEntity().Placement().mTranslation + CVector3f::skUpVector, CJumpParameters(),
                         kJS_Loop, 0);
  }
  mCurrent = *mRequest;
  mRequest.clear();
  mState = mCurrent.mState;
  mWasOnGround = IsOnGround(mgr, controller);
  controller.ResetBreakLoop();
  if (mState == kJS_Launch) {
    if (!PlayLaunchAnimations(mgr, parameters)) {
      TakeOff(mgr, parameters, kJS_Arc);
    }
  } else {
    TakeOff(mgr, parameters, mCurrent.mState);
  }
}

bool CAnimCtrlState_Jump::IsOnGround(const CStateManager& mgr, const CAnimationController& controller) const {
  return NJumpUtils::IsOnGround(mgr, controller);
}

bool CAnimCtrlState_Jump::PlayLaunchAnimations(CStateManager& mgr, CParameters& parameters) {
  if (PlayAnimationsForJumpState(mgr, parameters, kJS_Launch)) {
    mState = kJS_Launch;
    return true;
  }
  return false;
}

void CAnimCtrlState_Jump::TakeOff(CStateManager& mgr, CParameters& parameters, EJumpState state) {
  CAnimationController& controller = parameters.mController;
  if ((mCurrent.mFlags & kJF_OnlyFromGround) != 0) {
    mWasOnGround = IsOnGround(mgr, controller);
  }
  if ((mCurrent.mFlags & kJF_TakeOff) != 0) {
    if (CDynamicActorCollisionGOC* collision = CDynamicActorCollisionGOC::CastToPtr(controller.GetPhysics())) {
      if (CPhysicsObject* object = collision->PhysicsObject(mgr)) {
        switch (mCurrent.mParameters.mMethod) {
        case CJumpParameters::kM_Default:
        case CJumpParameters::kM_Height:
        case CJumpParameters::kM_HeightAndTime: {
          CTransform4f xf = object->GetTransform();
          if (xf.CanMakeUpright()) {
            xf.MakeUpright();
          }
          const CVector3f target =
              (mCurrent.mFlags & kJF_LocalTarget) != 0 ? xf * mCurrent.mTarget : mCurrent.mTarget;
          const CJumpCalculations jump(mCurrent.mParameters, object->GetState().GetTranslation(), target);
          object->State().SetVelocity(jump.mVelocity);
          if (mCurrent.mParameters.mMethod == CJumpParameters::kM_HeightAndTime) {
            object->State().SetConstantForce(object->GetState().GetMass() * jump.mGravity * CVector3f::skDownVector);
          }
          mArcTime = jump.mTimeToApex + jump.mTimeFromApex;
          if (mCurrent.mParameters.mMethod == CJumpParameters::kM_Height ||
              mCurrent.mParameters.mMethod == CJumpParameters::kM_HeightAndTime) {
            mScaleArcTime = true;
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
    OnLaunchSignal(mgr);
  }
  if (state != kJS_Arc || !PlayJumpArcAnimations(mgr, parameters)) {
    PlayLoopAnimations(mgr, parameters);
  }
}

void CAnimCtrlState_Jump::Update(CStateManager& mgr, EFSMStateMsg msg, CParameters& parameters, float dt) {
  CAnimationController& controller = parameters.mController;
  switch (msg) {
  case kFSM_Activate: {
    const bool paused = mState == kJS_Paused;
    Update_EnterState(mgr, parameters, controller);
    if (paused) {
      mStateBeforePause = mState;
      mState = kJS_Paused;
    }
    break;
  }
  case kFSM_Update:
    switch (mState) {
    case kJS_Launch:
      if (controller.IsAnimOver()) {
        TakeOff(mgr, parameters, kJS_Arc);
      } else if (parameters.mRotation.mLaunch) {
        controller.FaceDirection(mgr, controller.GetTargetFacing(), dt, dt);
      }
      if (!mWasOnGround && (mCurrent.mFlags & kJF_OnlyFromGround) == 0) {
        CheckForLand(mgr, controller, parameters);
      }
      break;
    case kJS_Arc:
      if (parameters.mRotation.mArc) {
        controller.FaceDirection(mgr, controller.GetTargetFacing(), dt, dt);
      }
      if (!CheckForLand(mgr, controller, parameters) && controller.IsAnimOver()) {
        PlayLoopAnimations(mgr, parameters);
      }
      break;
    case kJS_Loop:
      if (parameters.mRotation.mLoop) {
        controller.FaceDirection(mgr, controller.GetTargetFacing(), dt, dt);
      }
      if (controller.IsLoopBroken()) {
        ForceLand(mgr, controller, parameters);
      } else {
        CheckForLand(mgr, controller, parameters);
      }
      break;
    case kJS_Land:
      if (parameters.mRotation.mLand) {
        controller.FaceDirection(mgr, controller.GetTargetFacing(), dt, dt);
      }
      if (controller.IsAnimOver()) {
        mState = kJS_Over;
      }
      break;
    default:
      break;
    }
    break;
  case kFSM_Deactivate:
    mState = kJS_Over;
    if (mCurrent.mParameters.mMethod == CJumpParameters::kM_HeightAndTime) {
      if (CDynamicActorCollisionGOC* collision = CDynamicActorCollisionGOC::CastToPtr(controller.GetPhysics())) {
        if (CPhysicsObject* object = collision->PhysicsObject(mgr)) {
          object->State().SetConstantForce(collision->GetWeight());
        }
      }
    }
    break;
  }
}

bool CAnimCtrlState_Jump::CheckForLand(CStateManager& mgr, CAnimationController& controller,
                                       CParameters& parameters) {
  if (IsOnGround(mgr, parameters.mController)) {
    ForceLand(mgr, controller, parameters);
    return true;
  }
  return false;
}

void CAnimCtrlState_Jump::PlayLoopAnimations(CStateManager& mgr, CParameters& parameters) {
  mState = kJS_Loop;
  PlayAnimationsForJumpState(mgr, parameters, kJS_Loop);
}

void CAnimCtrlState_Jump::ForceLand(CStateManager& mgr, CAnimationController& controller, CParameters& parameters) {
  mState = PlayAnimationsForJumpState(mgr, parameters, kJS_Land) ? kJS_Land : kJS_Over;
}

bool CAnimCtrlState_Jump::PlayAnimationsForJumpState(CStateManager& mgr, CParameters& parameters, EJumpState state) {
  const ELoopAnimation loop = state == kJS_Loop ? kLA_Yes : kLA_No;
  if (!PlayAnimation(mgr, parameters.mController, parameters.mInfo.GetAnimationInfoForJumpState(state), loop, state,
                     kAT_Master, parameters.mController.GetGridParameters())) {
    return false;
  }
  if (parameters.mSlaveInfo.valid()) {
    const CAnimationInfo& info = parameters.mSlaveInfo->GetAnimationInfoForJumpState(state);
    parameters.mController.CacheSlaveAnimation(info, loop);
    for (rstl::vector< CAnimationController* >::iterator it = parameters.mSlaves.begin();
         it != parameters.mSlaves.end(); ++it) {
      PlayAnimation(mgr, **it, info, loop, state, kAT_Slave, parameters.mController.GetGridParameters());
    }
  }
  return true;
}

bool CAnimCtrlState_Jump::PlayJumpArcAnimations(CStateManager& mgr, CParameters& parameters) {
  if (PlayAnimationsForJumpState(mgr, parameters, kJS_Arc)) {
    mState = kJS_Arc;
    return true;
  }
  return false;
}

bool CAnimCtrlState_Jump::PlayLandAnimations(CStateManager& mgr, CParameters& parameters) {
  if (PlayAnimationsForJumpState(mgr, parameters, kJS_Land)) {
    mState = kJS_Land;
    return true;
  }
  return false;
}

bool CAnimCtrlState_Jump::PlayAnimation(CStateManager& mgr, CAnimationController& controller,
                                        const CAnimationInfo& info, ELoopAnimation loop, EJumpState state,
                                        EAnimationTarget target, const CVector2f& gridParameters) {
  const int anim = controller.ResolveAnimationIdFromInfo(mgr, info).second;
  if (anim == -1) {
    return false;
  }
  CAnimPlaybackParms parms = GetAnimPlaybackParmsForJumpState(anim, state);
  parms.SetGridParameters(controller.SelectGridParameters(gridParameters));
  const CAnimationController::SAnimationParameters parameters(parms, loop, info.GetMirroring());
  if (target == kAT_Master) {
    controller.SetCurrentAnimation(parameters);
  } else {
    controller.RequestSlaveAnimation(parameters);
  }
  return true;
}

CAnimPlaybackParms CAnimCtrlState_Jump::GetAnimPlaybackParmsForJumpState(int anim, EJumpState state) {
  if (state == kJS_Arc && mScaleArcTime) {
    mScaleArcTime = false;
    return CAnimPlaybackParms(anim, rstl::optional_object< CVector2f >(), mArcTime);
  }
  return CAnimPlaybackParms(anim, rstl::optional_object< CVector2f >());
}

void CAnimCtrlState_Jump::OnLaunchSignal(CStateManager& mgr) { mLaunchSignal.Send(mgr); }

void CAnimCtrlState_Jump::SetJumpArcTimeScale(float time) {
  mArcTime = time;
  mScaleArcTime = true;
}

void CAnimCtrlState_Jump::ExitJumpStateImmediately(CStateManager& mgr, CAnimationController& controller) {
  mState = kJS_Over;
}

CAnimCtrlState_Jump::CJumpAnimationInfo&
CAnimCtrlState_Jump::CJumpAnimationInfo::operator=(CJumpAnimationInfo&& other) = default;
