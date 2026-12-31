#pragma once

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimCtrlState_Cycle.hpp"
#include "MetroidPrime/CAnimCtrlState_FlyerLocomotion.hpp"
#include "MetroidPrime/CAnimCtrlState_HalfCycleLocomotion.hpp"
#include "MetroidPrime/CAnimCtrlState_Jump.hpp"
#include "MetroidPrime/CAnimCtrlState_Locomotion.hpp"
#include "MetroidPrime/CAnimCtrlState_ParkourJump.hpp"
#include "MetroidPrime/CAnimCtrlState_Scripted.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CChar;
class CEntityGOC;
class IPhysicsGOC;

// Drives an entity's animations. The names of the fields and enum values are guesses.
class CAnimationController {
public:
  typedef TSignalR< void, CStateManager&, const EFSMStateMsg, const CFSMProperties&, const float > TPreUpdateSignal;
  typedef TFunctorR< const CFSMParameterData, const CStateManager&, const CFSMParameterData& > TParameterDataRemapFunctor;
  typedef TFunctorR< const bool, CStateManager&, const CVector3f&, const float, const float > TFaceDirectionFunctor;
  typedef TFunctorR< void, CStateManager&, CAnimPlaybackParms& > TAnimPlaybackParmsFunctor;

  enum EAnimationChannel { kAC_Primary, kAC_Other };
  enum EAdjustRotation { kAR_No, kAR_Yes };

  // What to play next.
  struct SAnimationParameters {
    inline SAnimationParameters(const CAnimPlaybackParms& parms, NAnimationController::ELoopAnimation loop,
                                NAnimationController::EMirroringMode mirroring,
                                NAnimationController::ESnapTransitionAfterReset snap = NAnimationController::kSTAR_No)
    : mParms(parms), mLoop(loop), mMirroring(mirroring), mSnap(snap) {}

    CAnimPlaybackParms mParms;
    NAnimationController::ELoopAnimation mLoop;
    NAnimationController::EMirroringMode mMirroring;
    NAnimationController::ESnapTransitionAfterReset mSnap;
  };
  CHECK_SIZEOF(SAnimationParameters, 0x38);
  typedef TSignalR< void, CStateManager&, const SAnimationParameters& > TPlayAnimationSignal;

  CAnimationController(CEntityGOC& entity, CChar& character, IPhysicsGOC* physics, CFSMController& controller,
                       EAnimationChannel channel, float turnSpeed, float playbackRate);
  ~CAnimationController();

  bool InitializeStateMachine(CStateManager& mgr);
  void ResetAndStartFSM(CStateManager& mgr, NAnimationController::ESnapTransitionAfterReset snap,
                        const rstl::vector< CAnimationController* >& slaves);
  void Update(CStateManager& mgr, float dt, float scaledDt, float timeScale);
  float FinalChannelPlaybackRate(float rate, float channelRate, float minimum);
  void PlayCachedAnimation(CStateManager& mgr);
  void Reset();
  CFiniteStateMachineInstance& StateMachineInstance();
  const CFiniteStateMachineInstance& GetStateMachineInstance() const;
  void SetParameterDataRemapFunctor(const TParameterDataRemapFunctor& functor);
  void SetFunctorToOverrideFaceDirection(const TFaceDirectionFunctor& functor);
  CPASSearchResult ResolveAnimationIdFromInfo(CStateManager& mgr,
                                              const NAnimationController::CAnimationInfo& info) const;
  CPASSearchResult ResolveAnimationId(CStateManager& mgr, const CFSMParameterData& parameters) const;
  rstl::optional_object< CFSMParameterData > ParameterRemap(const CStateManager& mgr,
                                                            const CFSMParameterData& parameters) const;
  int ResolveAnimIdReference(int id) const;
  CAutoVarFSM& AutoVarFSM();
  const CAutoVarFSM& GetAutoVarFSM() const;
  void EmitPreUpdateSignal(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void OneShotAnimation(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void SetCurrentAnimation(const SAnimationParameters& parameters);
  void FaceDirection(CStateManager& mgr, const CVector3f& direction, float turnTime, float dt);
  void LoopingAnimation(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  bool PlayAnimation(CStateManager& mgr, EFSMStateMsg msg, int anim, NAnimationController::ELoopAnimation loop,
                     NAnimationController::EMirroringMode mirroring, EAdjustRotation adjustRotation, float dt,
                     NAnimationController::EAnimationTarget target, const CVector2f& gridParameters);
  void RequestSlaveAnimation(const SAnimationParameters& parameters);
  bool PlayAnimation(CStateManager& mgr, EFSMStateMsg msg, const CFSMParameterData& parameters,
                     NAnimationController::ELoopAnimation loop, NAnimationController::EMirroringMode mirroring,
                     EAdjustRotation adjustRotation, float dt, NAnimationController::EAnimationTarget target,
                     const CVector2f& gridParameters);
  CRelAngle GetAngleFromDesiredDirection(const CVector3f& direction) const;
  void CacheSlaveAnimation(const NAnimationController::CAnimationInfo& info,
                           NAnimationController::ELoopAnimation loop);
  rstl::optional_object< float > GetAnimTimeRemaining() const;
  int GetCachedAnimId() const;
  float GetPreviousPlaybackRate() const;
  void MultiplyPlaybackRateForTimeScaling(float rate);
  void MultiplyPlaybackRateForPrototyping(float rate);
  void SetSlavePlaybackRate(float rate);
  float GetBasePlaybackRate() const;
  void SetLocomotionPlaybackRate(float rate);
  float GetLocomotionPlaybackRate() const;
  float GetPreviousLocomotionPlaybackRate() const;

  // The game inlines these; the names are guesses.
  inline CEntityGOC& GetEntity() const { return mEntity; }
  inline void SetTurnSpeed(float degrees) { mTurnSpeed = degrees; }
  inline float GetTurnSpeed() const { return mTurnSpeed; }
  inline void SetUp(const rstl::optional_object< CVector3f >& up) { mUp = up; }
  inline const CVector3f& GetSteering() const { return mSteering; }
  inline void SetSteering(const CVector3f& steering) { mSteering = steering; }
  inline const CVector3f& GetFaceDirection() const { return mFaceDirection; }
  inline void SetFaceDirection(const CVector3f& direction) { mFaceDirection = direction; }
  inline const CVector3f& GetTargetFacing() const { return mTargetFacing; }
  inline void SetTargetFacing(const CVector3f& direction) { mTargetFacing = direction; }
  inline TPreUpdateSignal& PreUpdateSignal() { return mPreUpdateSignal; }
  inline CChar& GetChar() const { return mChar; }
  inline IPhysicsGOC* GetPhysics() const { return mPhysics; }
  inline CFSMController& GetFSMController() const { return mController; }
  inline CAnimCtrlState_Cycle& CycleState() { return mCycle; }
  inline const CAnimCtrlState_Cycle& GetCycleState() const { return mCycle; }
  inline CAnimCtrlState_FlyerLocomotion& FlyerLocomotionState() { return mFlyerLocomotion; }
  inline CAnimCtrlState_Jump& JumpState() { return mJump; }
  inline const CAnimCtrlState_Jump& GetJumpState() const { return mJump; }
  inline CAnimCtrlState_ParkourJump& ParkourJumpState() { return mParkourJump; }
  inline const CAnimCtrlState_ParkourJump& GetParkourJumpState() const { return mParkourJump; }
  inline CAnimCtrlState_Locomotion& LocomotionState() { return mLocomotion; }
  inline const CAnimCtrlState_Locomotion& GetLocomotionState() const { return mLocomotion; }
  inline CAnimCtrlState_Scripted& ScriptedState() { return mScripted; }
  inline const CAnimCtrlState_Scripted& GetScriptedState() const { return mScripted; }
  inline CAnimCtrlState_HalfCycleLocomotion& HalfCycleLocomotionState() { return mHalfCycleLocomotion; }
  inline bool IsAtFullPlaybackRate() const { return mPlaybackRate >= mFullPlaybackRate; }
  inline bool IsBelowFullPlaybackRate() const { return mPlaybackRate < mFullPlaybackRate; }
  inline void BreakLoop() { mBreakLoop = true; }
  inline void ResetBreakLoop() { mBreakLoop = false; }
  inline bool IsLoopBroken() const { return mBreakLoop; }
  inline bool IsAnimOver() const { return mAnimOver; }
  inline bool HasJustBeenReset() const { return mJustReset; }
  inline void SetJustReset() { mJustReset = true; }
  inline void SnapToNextAnimation() { mSnapToNext = true; }
  inline int GetCurrentAnim() const { return mCurrentAnim; }
  inline const rstl::optional_object< SAnimationParameters >& GetCachedAnimation() const { return mCachedAnimation; }
  inline int GetSide() const { return mSide; }
  inline void SetSide(int side) { mSide = side; } // an EAnimationFacing
  inline bool AcceptsSlaveAnimations() const { return mAcceptsSlaveAnimations; }
  inline void SetAcceptsSlaveAnimations(bool accepts) { mAcceptsSlaveAnimations = accepts; }
  inline void SetGridParameters(const CVector2f& parameters) {
    mGridParameters = parameters;
    mHasGridParameters = true;
  }
  inline const CVector2f& GetGridParameters() const { return mGridParameters; }
  // These if it uses any.
  inline rstl::optional_object< CVector2f > SelectGridParameters(const CVector2f& parameters) const {
    return mHasGridParameters ? rstl::optional_object< CVector2f >(parameters)
                              : rstl::optional_object< CVector2f >();
  }
  inline void SetAnimPlaybackParmsFunctor(const TAnimPlaybackParmsFunctor& functor) { mPlaybackParmsFunctor = functor; }
  inline TPlayAnimationSignal& PlayAnimationSignal() { return mPlayAnimationSignal; }

private:
  // The animation for those that move with this one.
  struct SSlaveAnimation {
    inline SSlaveAnimation(const NAnimationController::CAnimationInfo& info, NAnimationController::ELoopAnimation loop)
    : mInfo(info), mLoop(loop), mTime(0.f) {}

    NAnimationController::CAnimationInfo mInfo;
    NAnimationController::ELoopAnimation mLoop;
    float mTime; // how far the master's is
  };

  CEntityGOC& mEntity;
  CChar& mChar;
  IPhysicsGOC* mPhysics;
  CFSMController& mController;
  EAnimationChannel mChannel;
  float mTurnSpeed; // degrees in a second
  CAnimCtrlState_Cycle mCycle;
  CAnimCtrlState_FlyerLocomotion mFlyerLocomotion;
  CAnimCtrlState_Jump mJump;
  CAnimCtrlState_ParkourJump mParkourJump;
  CAnimCtrlState_Locomotion mLocomotion;
  CAnimCtrlState_Scripted mScripted;
  CAnimCtrlState_HalfCycleLocomotion mHalfCycleLocomotion;
  rstl::optional_object< CVector3f > mUp;
  CVector3f mSteering;
  CVector3f mFaceDirection;
  CVector3f mTargetFacing;
  CVector2f mGridParameters;
  rstl::optional_object< SAnimationParameters > mCachedAnimation;
  SSlaveAnimation mSlaveAnimation;
  int mCurrentAnim; // -1 for none
  TPreUpdateSignal mPreUpdateSignal;
  TPlayAnimationSignal mPlayAnimationSignal;
  TAnimPlaybackParmsFunctor mPlaybackParmsFunctor;
  TParameterDataRemapFunctor mParameterDataRemapFunctor;
  TFaceDirectionFunctor mFaceDirectionFunctor;
  int mSide;
  bool mAnimOver;
  bool mInitialized;
  bool mSnapToNext;
  bool mJustReset;
  bool mBreakLoop;
  bool mMirrored;
  bool mAcceptsSlaveAnimations;
  bool mHasSlavePlaybackRate;
  bool mHasGridParameters;
  float mPlaybackRate;
  float mPreviousPlaybackRate;
  float mBasePlaybackRate;
  float mTimeScale;
  float mLocomotionPlaybackRate;
  float mPreviousLocomotionPlaybackRate;
  float mFullPlaybackRate; // 0.95
};
CHECK_SIZEOF(CAnimationController, 0x4c8);
