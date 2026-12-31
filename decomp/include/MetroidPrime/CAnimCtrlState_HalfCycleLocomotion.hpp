#pragma once

#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationController;
class CFSMProperties;
class CStateManager;
struct SLdrFSMEditorHalfCycleLocomotion;
struct SLdrFSMEditorMasterSlaveHalfCycleLocomotion;
struct SLdrFSMEditorPASHalfCycleLocomotion;
struct SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion;
enum EFSMStateMsg : int;

// The part of an animation controller that walks and runs with an animation for each step. The names of the fields and
// enum values are guesses.
class CAnimCtrlState_HalfCycleLocomotion {
public:
  enum ELocoState { kLS_Idle, kLS_Walk, kLS_Run };
  enum EHalfCycle { kHC_Left, kHC_Right };

  class CStateAnimData {
  public:
    CStateAnimData();
    CStateAnimData(CStateManager& mgr, CAnimationController& controller, const CFSMProperties& properties);

    ELocoState FindBestLocomotionState(float speed) const;
    ELocoState FindBestLocomotionStateWithPhaseBlendingTest(float speed, ELocoState state, bool blending) const;

    float mWalkSpeed;
    float mRunSpeed;
    float mMinSpeed;
    float mMinWalkRate;
    float mMaxWalkRate;
    float mMinRunRate;
    float mMinStateTime;
    NAnimationController::EMirroringMode mMirroring;
  };
  CHECK_SIZEOF(CStateAnimData, 0x20);

  CAnimCtrlState_HalfCycleLocomotion();

  void Reset();
  void Update(CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
              EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void UpdateLocomotion(CStateManager& mgr, CAnimationController& controller,
                        rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                        const CFSMProperties& properties, float dt);
  void AdvanceHalfCycleState();
  void PlayAnimation(CStateManager& mgr, CAnimationController& controller,
                     rstl::vector< CAnimationController* >& slaves, const CFSMProperties& properties,
                     const CStateAnimData& data, float speed);
  float GetAnimPlaybackRate(ELocoState state, float speed, const CStateAnimData& data) const;
  NAnimationController::CAnimationInfo GetAnimInfo(ELocoState state, const CFSMProperties& properties,
                                                   NAnimationController::EAnimationTarget target) const;
  NAnimationController::CAnimationInfo GetAnimInfo(ELocoState state,
                                                   const SLdrFSMEditorHalfCycleLocomotion& properties) const;
  NAnimationController::CAnimationInfo
  GetAnimInfoFromParms(ELocoState state, const SLdrFSMEditorPASHalfCycleLocomotion& properties) const;
  NAnimationController::CAnimationInfo
  GetMasterSlaveAnimInfo(ELocoState state, const SLdrFSMEditorMasterSlaveHalfCycleLocomotion& properties,
                         NAnimationController::EAnimationTarget target) const;
  NAnimationController::CAnimationInfo
  GetMasterSlaveAnimInfoFromParms(ELocoState state, const SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion& properties,
                                  NAnimationController::EAnimationTarget target) const;

private:
  float mSpeed;
  float mStateTime;
  ELocoState mState;
  EHalfCycle mHalfCycle;
  EHalfCycle mFirstHalfCycle;
  CStateAnimData mData;
  bool mAllowPhaseBlending;
  bool mUpdated;
  bool mKeepState;
};
CHECK_SIZEOF(CAnimCtrlState_HalfCycleLocomotion, 0x38);
