#pragma once

#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationController;
class CFSMProperties;
class CStateManager;
class CVector3f;
enum EFSMStateMsg : int;

// The part of an animation controller that walks and runs. The names of the fields and enum values are guesses.
class CAnimCtrlState_Locomotion {
public:
  enum ELocoState { kLS_Idle, kLS_Walk, kLS_Jog, kLS_Run, kLS_Sprint };
  typedef TFunctorR< const ELocoState, const CStateManager&, const float > TChooseStateFunctor;

  // Idle or forward.
  class CForwardLocoAnimInfo {
  public:
    CForwardLocoAnimInfo();
    CForwardLocoAnimInfo(CStateManager& mgr, CAnimationController& controller, const CFSMProperties& properties);

    float mSpeed; // of the forward animation
    float mMinSpeed;
    bool mUseAlternatives;
    bool mNeverLoop;
  };
  CHECK_SIZEOF(CForwardLocoAnimInfo, 0xc);

  // Idle or one of four speeds, played faster or slower to fit. Jogging and running are optional.
  class CTimeScaledLocoAnimInfo {
  public:
    CTimeScaledLocoAnimInfo();
    CTimeScaledLocoAnimInfo(CStateManager& mgr, CAnimationController& controller, const CFSMProperties& properties);

    ELocoState FindBestLocomotionState(float speed) const;

    float mWalkSpeed;
    float mJogSpeed;
    float mRunSpeed;
    float mSprintSpeed;
    float mMinSpeed;
    float mInvWalkSpeed;
    float mInvJogSpeed;
    float mInvRunSpeed;
    float mInvSprintSpeed;
    float mMinWalkRate;
    float mMaxWalkRate;
    float mMinJogRate;
    float mMaxJogRate;
    float mMinRunRate;
    float mMaxRunRate;
    float mMinSprintRate;
    float mMinStateTime;
    bool mUseAlternatives;
    bool mScaleSpeed; // the steering is a part of the highest speed
    bool mHasJog;
    bool mHasRun;
    bool mNeverLoop;
  };
  CHECK_SIZEOF(CTimeScaledLocoAnimInfo, 0x4c);

  CAnimCtrlState_Locomotion();

  void ResetFrameVariables();
  void FullReset();
  void ChooseLocomotionStateFunctorUpdate(EFSMStateMsg msg, const TChooseStateFunctor& functor);
  void Update(CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
              EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void UpdateForwardLocomotion(CStateManager& mgr, CAnimationController& controller,
                               rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                               const CFSMProperties& properties, float dt);
  void UpdateTimeScaledForwardLocomotion(CStateManager& mgr, CAnimationController& controller,
                                         rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                                         const CFSMProperties& properties, float dt);
  int GetNumFramesSinceActive(const CStateManager& mgr) const;
  ELocoState GetLocomotionStateForSpeed(const CStateManager& mgr, float speed) const;
  float GetMaxNonScaledSpeed() const;
  bool PlayLocomotionAnimations(CStateManager& mgr, const CFSMProperties& properties,
                                CAnimationController& controller, rstl::vector< CAnimationController* >& slaves);
  const CVector3f& GetFaceDirection(const CAnimationController& controller) const;
  float GetTimeScaledLocoAnimPlaybackRate(ELocoState state, float speed, const CTimeScaledLocoAnimInfo& info) const;
  NAnimationController::CAnimationInfo
  GetLocomotionAnimationInfo(ELocoState state, const CFSMProperties& properties,
                             NAnimationController::EAnimationTarget target) const;
  template < typename T >
  NAnimationController::CAnimationInfo GetTimeScaledForwardLocomotionAnimationInfo(ELocoState state,
                                                                                   const T& properties) const;
  template < typename T >
  NAnimationController::CAnimationInfo
  GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(ELocoState state, const T& properties,
                                                         NAnimationController::EAnimationTarget target) const;

  // The game inlines it; the name is a guess.
  inline ELocoState GetState() const { return mState; }
  inline void SetSpeed(float speed) { mSpeed = speed; }
  inline const CTimeScaledLocoAnimInfo& GetTimeScaledInfo() const { return mTimeScaledInfo; } // the name is a guess

private:
  float mSpeed;
  float mStateTime;
  int x8_;
  int xc_;
  ELocoState mState;
  int mAlternatives; // how many animations fit as well
  int mLastActiveFrame;
  TChooseStateFunctor mChooseState;
  CForwardLocoAnimInfo mForwardInfo;
  CTimeScaledLocoAnimInfo mTimeScaledInfo;
  bool mUpdated;
  bool mActive;
};
CHECK_SIZEOF(CAnimCtrlState_Locomotion, 0xa0);
