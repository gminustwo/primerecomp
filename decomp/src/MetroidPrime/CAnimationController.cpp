#include "MetroidPrime/CAnimationController.hpp"

#include "Kyoto/Animation/CAnimTime.hpp"
#include "Kyoto/Animation/CAnimValues.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASLooping.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASOneShot.hpp"

using namespace NAnimationController;

// The name is a guess.
static inline CVector3f remove_part_along(const CVector3f& v, const CVector3f& along) {
  const float magSquared = along.MagSquared();
  if (magSquared == 0.f) {
    return v - CVector3f::skZeroVector;
  }
  return v - along * (CVector3f::Dot(along, v) / magSquared);
}

CAnimationController::CAnimationController(CEntityGOC& entity, CChar& character, IPhysicsGOC* physics,
                                           CFSMController& controller, EAnimationChannel channel, float turnSpeed,
                                           float playbackRate)
: mEntity(entity)
, mChar(character)
, mPhysics(physics)
, mController(controller)
, mChannel(channel)
, mTurnSpeed(turnSpeed)
, mParkourJump()
, mSteering(CVector3f::skZeroVector)
, mFaceDirection(CVector3f::skZeroVector)
, mTargetFacing(CVector3f::skZeroVector)
, mGridParameters(CVector2f::skZeroVector)
, mSlaveAnimation(CAnimationInfo(-1, kMM_None), kLA_No)
, mCurrentAnim(-1)
, mPlaybackParmsFunctor()
, mParameterDataRemapFunctor()
, mFaceDirectionFunctor()
, mSide(1)
, mAnimOver(false)
, mInitialized(false)
, mSnapToNext(true)
, mJustReset(false)
, mBreakLoop(false)
, mMirrored(false)
, mAcceptsSlaveAnimations(true)
, mHasSlavePlaybackRate(false)
, mHasGridParameters(false)
, mPlaybackRate(1.f)
, mPreviousPlaybackRate(playbackRate)
, mBasePlaybackRate(playbackRate)
, mTimeScale(1.f)
, mLocomotionPlaybackRate(1.f)
, mPreviousLocomotionPlaybackRate(1.f)
, mFullPlaybackRate(0.95f) {}

CAnimationController::~CAnimationController() = default;

bool CAnimationController::InitializeStateMachine(CStateManager& mgr) {
  if (!mInitialized) {
    ResetAndStartFSM(mgr, kSTAR_Yes, rstl::vector< CAnimationController* >());
    mInitialized = true;
  }
  return true;
}

void CAnimationController::ResetAndStartFSM(CStateManager& mgr, ESnapTransitionAfterReset snap,
                                            const rstl::vector< CAnimationController* >& slaves) {
  if (snap == kSTAR_Yes) {
    mSnapToNext = true;
    mCurrentAnim = -1;
    for (rstl::vector< CAnimationController* >::const_iterator it = slaves.begin(); it != slaves.end(); ++it) {
      if (CAnimationController* slave = *it) {
        slave->mSnapToNext = true;
        slave->mJustReset = true;
        slave->mCurrentAnim = -1;
      }
    }
  }
  StateMachineInstance().ResetAndStartFSM(mgr);
  PlayCachedAnimation(mgr);
  for (rstl::vector< CAnimationController* >::const_iterator it = slaves.begin(); it != slaves.end(); ++it) {
    if (CAnimationController* slave = *it) {
      slave->PlayCachedAnimation(mgr);
    }
  }
  if (snap == kSTAR_Yes) {
    mJustReset = true;
  }
}

void CAnimationController::Update(CStateManager& mgr, float dt, float scaledDt, float timeScale) {
  mTimeScale = timeScale;
  if (mCurrentAnim != -1) {
    mAnimOver = mChar.IsAnimOverExt(mCurrentAnim, dt);
  }
  mController.Think(mgr, dt);

  const float minimum = float(CAnimTime::skRatePrecisionInv);
  float rate = mPlaybackRate;
  if (!mHasSlavePlaybackRate) {
    rate *= mBasePlaybackRate * timeScale;
  }
  float locomotionRate = mLocomotionPlaybackRate;
  rate = CMath::FastMax(rate, minimum);
  mChar.SetPlaybackRate(rate);
  if (mChannel == kAC_Primary) {
    const rstl::optional_object< int > channel = mChar.GetChannelIdxByName(CAnimValues::skPrimaryChannelName);
    if (channel.valid()) {
      locomotionRate = FinalChannelPlaybackRate(rate, mLocomotionPlaybackRate, minimum);
      mChar.SetChannelRate(*channel, locomotionRate);
    }
  }
  PlayCachedAnimation(mgr);
  if (mSlaveAnimation.mInfo.IsValid()) {
    const rstl::optional_object< double > phase = mChar.GetRightMostAnimationPhase(false);
    mSlaveAnimation.mTime =
        phase.valid() ? mChar.GetAnimationDuration(mCurrentAnim, &mGridParameters) * float(*phase) : 0.f;
  }
  mAnimOver = mCurrentAnim == -1 ? !mChar.IsAnimTimeRemaining(dt) : mChar.IsAnimOverExt(mCurrentAnim, dt);
  mPreviousPlaybackRate = rate;
  mPreviousLocomotionPlaybackRate = locomotionRate;
  Reset();
}

float CAnimationController::FinalChannelPlaybackRate(float rate, float channelRate, float minimum) {
  const float product = rate * channelRate;
  const float final = CMath::FastMax(product, minimum);
  return product == final ? channelRate : final / rate;
}

void CAnimationController::PlayCachedAnimation(CStateManager& mgr) {
  if (mCachedAnimation.valid()) {
    const SAnimationParameters& cached = *mCachedAnimation;
    mMirrored = cached.mParms.IsMirrored();
    switch (cached.mMirroring) {
    case kMM_LeftSide:
      mMirrored = mSide == 0;
      break;
    case kMM_RightSide:
      mMirrored = mSide == 1;
      break;
    default:
      break;
    }
    CAnimPlaybackParms parms(cached.mParms);
    parms.SetMirrored(mMirrored);
    parms.SetSnap(mSnapToNext || cached.mSnap == kSTAR_Yes);
    if (mPlaybackParmsFunctor) {
      mPlaybackParmsFunctor(mgr, parms);
    }
    parms.SetLoop(cached.mLoop == kLA_Yes);
    mChar.PlayAnimation(parms);
    mCurrentAnim = cached.mParms.GetAnim();
    mAnimOver = false;
    mBreakLoop = false;
    mSnapToNext = false;
    SAnimationParameters played(cached);
    played.mParms = parms;
    mPlayAnimationSignal.Send(mgr, played);
  }
  mCachedAnimation.clear();
}

void CAnimationController::Reset() {
  mUp.clear();
  mSteering = CVector3f::skZeroVector;
  mFaceDirection = CVector3f::skZeroVector;
  mTargetFacing = CVector3f::skZeroVector;
  mGridParameters = CVector2f::skZeroVector;
  mJustReset = false;
  mHasSlavePlaybackRate = false;
  mHasGridParameters = false;
  mPlaybackRate = 1.f;
  mTimeScale = 1.f;
  mLocomotionPlaybackRate = 1.f;
  mCycle.Reset();
  mFlyerLocomotion.Reset();
  mJump.Reset();
  mParkourJump.Reset();
  mLocomotion.ResetFrameVariables();
  mHalfCycleLocomotion.Reset();
  mScripted.Reset();
}

CFiniteStateMachineInstance& CAnimationController::StateMachineInstance() { return mController.StateMachine(); }

const CFiniteStateMachineInstance& CAnimationController::GetStateMachineInstance() const {
  return mController.StateMachine();
}

void CAnimationController::SetParameterDataRemapFunctor(const TParameterDataRemapFunctor& functor) {
  mParameterDataRemapFunctor = functor;
}

void CAnimationController::SetFunctorToOverrideFaceDirection(const TFaceDirectionFunctor& functor) {
  mFaceDirectionFunctor = functor;
}

CPASSearchResult CAnimationController::ResolveAnimationIdFromInfo(CStateManager& mgr,
                                                                  const CAnimationInfo& info) const {
  if (info.GetParameters().valid()) {
    return ResolveAnimationId(mgr, *info.GetParameters());
  }
  return CPASSearchResult(100.f, info.GetAnim(), -1, 0);
}

CPASSearchResult CAnimationController::ResolveAnimationId(CStateManager& mgr,
                                                          const CFSMParameterData& parameters) const {
  const rstl::optional_object< CFSMParameterData > remapped = ParameterRemap(mgr, parameters);
  if (remapped.valid()) {
    return remapped->GetAnimationId(mChar, mEntity.GetArea()->Random());
  }
  return CPASSearchResult(0.f, -1, -1, 0);
}

rstl::optional_object< CFSMParameterData >
CAnimationController::ParameterRemap(const CStateManager& mgr, const CFSMParameterData& parameters) const {
  if (parameters.GetStateId() == -1) {
    return rstl::optional_object< CFSMParameterData >();
  }
  if (mParameterDataRemapFunctor) {
    return mParameterDataRemapFunctor(mgr, parameters);
  }
  return parameters;
}

int CAnimationController::ResolveAnimIdReference(int id) const {
  const rstl::optional_object< int > anim = mChar.GetInfo()->GetAnimIdxByLegacyId(id);
  return anim.valid() ? *anim : -1;
}

CAutoVarFSM& CAnimationController::AutoVarFSM() { return mController.Variables(); }

const CAutoVarFSM& CAnimationController::GetAutoVarFSM() const { return mController.Variables(); }

void CAnimationController::EmitPreUpdateSignal(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                               float dt) {
  mPreUpdateSignal.Send(mgr, msg, properties, dt);
}

void CAnimationController::OneShotAnimation(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                            float dt) {
  EmitPreUpdateSignal(mgr, msg, properties, dt);
  switch (msg) {
  case kFSM_Activate: {
    int anim = -1;
    EMirroringMode mirroring = kMM_None;
    if (properties.IsDataType(FSM_CRC("OneShot"))) {
      if (const SLdrFSMEditorOneShot* data = SLdrFSMEditorOneShot::GetProperties(properties)) {
        anim = ResolveAnimIdReference(data->mAnim);
        mirroring = EMirroringMode(data->mMirroring);
      }
    } else if (properties.IsDataType(FSM_CRC("PASOneShot"))) {
      if (const SLdrFSMEditorPASOneShot* data = SLdrFSMEditorPASOneShot::GetProperties(properties)) {
        anim = ResolveAnimationId(mgr, data->mParameters).second;
        mirroring = EMirroringMode(data->mMirroring);
      }
    }
    if (anim != -1) {
      SetCurrentAnimation(SAnimationParameters(CAnimPlaybackParms(anim, SelectGridParameters(mGridParameters)),
                                               kLA_No, mirroring));
    }
    break;
  }
  case kFSM_Update: {
    bool face = false;
    if (properties.IsDataType(FSM_CRC("OneShot"))) {
      if (const SLdrFSMEditorOneShot* data = SLdrFSMEditorOneShot::GetProperties(properties)) {
        face = data->mFaceDirection;
      }
    } else if (properties.IsDataType(FSM_CRC("PASOneShot"))) {
      if (const SLdrFSMEditorPASOneShot* data = SLdrFSMEditorPASOneShot::GetProperties(properties)) {
        face = data->mFaceDirection;
      }
    }
    if (face) {
      FaceDirection(mgr, mTargetFacing, dt, dt);
    }
    break;
  }
  default:
    break;
  }
}

void CAnimationController::SetCurrentAnimation(const SAnimationParameters& parameters) {
  if (parameters.mParms.GetAnim() != -1) {
    mCachedAnimation = parameters;
    mSlaveAnimation = SSlaveAnimation(CAnimationInfo(-1, kMM_None), kLA_No);
    if (mSnapToNext || mJustReset) {
      mCachedAnimation->mSnap = kSTAR_Yes;
    }
    mAnimOver = false;
    mBreakLoop = false;
  }
}

void CAnimationController::FaceDirection(CStateManager& mgr, const CVector3f& direction, float turnTime, float dt) {
  if (mFaceDirectionFunctor && mFaceDirectionFunctor(mgr, direction, turnTime, dt)) {
    return;
  }
  if (close_enough(dt, 0.f) || mPhysics == nullptr) {
    return;
  }
  const float degrees = mTurnSpeed * turnTime * mTimeScale;
  if (close_enough(degrees, 0.f)) {
    return;
  }
  if (CPhysicsObject* object = mPhysics->PhysicsObject(mgr)) {
    const CVector3f to = mUp.valid() ? remove_part_along(direction, *mUp)
                                     : CVector3f(direction.GetX(), 0.f, direction.GetZ());
    if (to.IsNormalizable()) {
      const CVector3f toUnit = to.AsNormalized();
      CVector3f from = mEntity.Placement().mTransform.GetColumn(2);
      from = mUp.valid() ? remove_part_along(from, *mUp) : CVector3f(from.GetX(), 0.f, from.GetZ());
      if (from.IsNormalizable()) {
        from = from.AsNormalized();
        const CRelAngle most = CRelAngle::FromDegrees(degrees);
        CAxisAngle turn;
        if (mUp.valid() && CVector3f::Dot(from, toUnit) <= -0.99981f) { // it would turn any way
          turn = CAxisAngle(CUnitVector3f(*mUp) * most.AsRadians());
        } else {
          turn = CAxisAngle::FromQuaternion(CQuaternion::SafeShortestRotationArcClamped(from, toUnit, most));
        }
        object->State().AddMomentumlessAngularImpulse(CAxisAngle(turn * (1.f / dt)));
      }
    }
  }
}

void CAnimationController::LoopingAnimation(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                            float dt) {
  EmitPreUpdateSignal(mgr, msg, properties, dt);
  switch (msg) {
  case kFSM_Activate: {
    int anim = -1;
    EMirroringMode mirroring = kMM_None;
    if (properties.IsDataType(FSM_CRC("Looping"))) {
      if (const SLdrFSMEditorLooping* data = SLdrFSMEditorLooping::GetProperties(properties)) {
        anim = ResolveAnimIdReference(data->mAnim);
        mirroring = EMirroringMode(data->mMirroring);
      }
    } else if (properties.IsDataType(FSM_CRC("PASLooping"))) {
      if (const SLdrFSMEditorPASLooping* data = SLdrFSMEditorPASLooping::GetProperties(properties)) {
        anim = ResolveAnimationId(mgr, data->mParameters).second;
        mirroring = EMirroringMode(data->mMirroring);
      }
    }
    if (anim != -1) {
      SetCurrentAnimation(SAnimationParameters(CAnimPlaybackParms(anim, SelectGridParameters(mGridParameters)),
                                               kLA_Yes, mirroring));
    }
    break;
  }
  case kFSM_Update: {
    bool face = false;
    if (properties.IsDataType(FSM_CRC("Looping"))) {
      if (const SLdrFSMEditorLooping* data = SLdrFSMEditorLooping::GetProperties(properties)) {
        face = data->mFaceDirection;
      }
    } else if (properties.IsDataType(FSM_CRC("PASLooping"))) {
      if (const SLdrFSMEditorPASLooping* data = SLdrFSMEditorPASLooping::GetProperties(properties)) {
        face = data->mFaceDirection;
      }
    }
    if (face) {
      FaceDirection(mgr, mTargetFacing, dt, dt);
    }
    break;
  }
  default:
    break;
  }
}

bool CAnimationController::PlayAnimation(CStateManager& mgr, EFSMStateMsg msg, int anim, ELoopAnimation loop,
                                         EMirroringMode mirroring, EAdjustRotation adjustRotation, float dt,
                                         EAnimationTarget target, const CVector2f& gridParameters) {
  switch (msg) {
  case kFSM_Activate:
    if (anim != -1) {
      const SAnimationParameters parameters(CAnimPlaybackParms(anim, SelectGridParameters(gridParameters)), loop,
                                            mirroring);
      if (target == kAT_Master) {
        SetCurrentAnimation(parameters);
      } else {
        RequestSlaveAnimation(parameters);
      }
      return true;
    }
    break;
  case kFSM_Update:
    if (adjustRotation == kAR_Yes) {
      FaceDirection(mgr, mTargetFacing, dt, dt);
    }
    break;
  default:
    break;
  }
  return false;
}

void CAnimationController::RequestSlaveAnimation(const SAnimationParameters& parameters) {
  if (mAcceptsSlaveAnimations) {
    SetCurrentAnimation(parameters);
  }
}

bool CAnimationController::PlayAnimation(CStateManager& mgr, EFSMStateMsg msg, const CFSMParameterData& parameters,
                                         ELoopAnimation loop, EMirroringMode mirroring,
                                         EAdjustRotation adjustRotation, float dt, EAnimationTarget target,
                                         const CVector2f& gridParameters) {
  const int anim = msg == kFSM_Activate ? ResolveAnimationId(mgr, parameters).second : -1;
  return PlayAnimation(mgr, msg, anim, loop, mirroring, adjustRotation, dt, target, gridParameters);
}

CRelAngle CAnimationController::GetAngleFromDesiredDirection(const CVector3f& direction) const {
  const CTransform4f& xf = mEntity.Placement().mTransform;
  const CUnitVector3f up(xf.GetColumn(1));
  const CPlane ground(up, CVector3f::Dot(up, CVector3f::skZeroVector));
  const CVector3f to = ground.GetClosestPoint(direction);
  if (to.IsNormalizable()) {
    const CVector3f forward = ground.GetClosestPoint(xf.GetColumn(2));
    if (forward.IsNormalizable()) {
      const float angle = CVector3f::GetAngleDiff(to, forward);
      return CRelAngle::FromRadians(CVector3f::Dot(xf.GetColumn(0), to) >= 0.f ? angle : -angle);
    }
  }
  return CRelAngle::FromRadians(0.f);
}

void CAnimationController::CacheSlaveAnimation(const CAnimationInfo& info, ELoopAnimation loop) {
  if (info.IsValid()) {
    mSlaveAnimation = SSlaveAnimation(info, loop);
  }
}

rstl::optional_object< float > CAnimationController::GetAnimTimeRemaining() const {
  return mChar.GetAnimTimeRemaining(false);
}

int CAnimationController::GetCachedAnimId() const {
  return mCachedAnimation.valid() ? mCachedAnimation->mParms.GetAnim() : -1;
}

float CAnimationController::GetPreviousPlaybackRate() const { return mPreviousPlaybackRate; }

void CAnimationController::MultiplyPlaybackRateForTimeScaling(float rate) { mPlaybackRate *= rate; }

void CAnimationController::MultiplyPlaybackRateForPrototyping(float rate) {
  if (mEntity.GetArea()->GetProductionWorkStage() != 4 && !mHasSlavePlaybackRate) {
    mPlaybackRate *= rate;
  }
}

void CAnimationController::SetSlavePlaybackRate(float rate) {
  mPlaybackRate = rate;
  mHasSlavePlaybackRate = true;
}

float CAnimationController::GetBasePlaybackRate() const { return mBasePlaybackRate; }

void CAnimationController::SetLocomotionPlaybackRate(float rate) { mLocomotionPlaybackRate = rate; }

float CAnimationController::GetLocomotionPlaybackRate() const { return mLocomotionPlaybackRate; }

float CAnimationController::GetPreviousLocomotionPlaybackRate() const { return mPreviousLocomotionPlaybackRate; }
