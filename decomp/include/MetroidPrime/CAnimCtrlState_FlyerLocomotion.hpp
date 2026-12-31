#pragma once

#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationController;
class CFSMProperties;
class CStateManager;
class CTransform4f;
class CVector3f;
struct SLdrFSMEditorFlyerForwardLocomotion;
struct SLdrFSMEditorMasterSlaveFlyerForwardLocomotion;
struct SLdrFSMEditorPASFlyerForwardLocomotion;
struct SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion;
enum EFSMStateMsg : int;

// The part of an animation controller that flies. The names of the fields and enum values are guesses.
class CAnimCtrlState_FlyerLocomotion {
public:
  enum EFlyerLocoState { kFLS_Idle, kFLS_Slow, kFLS_Medium, kFLS_Fast, kFLS_Ascend, kFLS_Descend };

  // Idle or forward.
  class CForwardLocoAnimInfo {
  public:
    CForwardLocoAnimInfo();
    CForwardLocoAnimInfo(const CFSMProperties& properties);
    CForwardLocoAnimInfo(const SLdrFSMEditorFlyerForwardLocomotion& properties);
    CForwardLocoAnimInfo(const SLdrFSMEditorPASFlyerForwardLocomotion& properties);
    CForwardLocoAnimInfo(const SLdrFSMEditorMasterSlaveFlyerForwardLocomotion& properties);
    CForwardLocoAnimInfo(const SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion& properties);

    float mMinSpeed;
    NAnimationController::EMirroringMode mMirroring;
    bool mUseAlternatives;
  };
  CHECK_SIZEOF(CForwardLocoAnimInfo, 0xc);

  // Idle, one of three speeds, played faster or slower to fit, up or down.
  class CFlyerTimeScaledLocoAnimInfo {
  public:
    CFlyerTimeScaledLocoAnimInfo();
    CFlyerTimeScaledLocoAnimInfo(CStateManager& mgr, CAnimationController& controller,
                                 const CFSMProperties& properties);

    EFlyerLocoState FindBestLocomotionState(const CTransform4f& xf, const CVector3f& steering, float speed) const;

    float mSlowSpeed;
    float mMediumSpeed;
    float mFastSpeed;
    float mMinSpeed;
    float mMinSlowRate;
    float mMaxSlowRate;
    float mMinMediumRate;
    float mMaxMediumRate;
    float mMinFastRate;
    float mMinStateTime;
    NAnimationController::EMirroringMode mMirroring;
    bool mUseAlternatives;
  };
  CHECK_SIZEOF(CFlyerTimeScaledLocoAnimInfo, 0x30);

  CAnimCtrlState_FlyerLocomotion();

  void Reset();
  const CVector3f& GetFaceDirection(const CAnimationController& controller) const;
  void UpdateForwardAnimation(CStateManager& mgr, CAnimationController& controller, EFSMStateMsg msg,
                              const CFSMProperties& properties, float dt);
  void UpdateForwardLocomotion(CStateManager& mgr, CAnimationController& controller,
                               rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                               const CFSMProperties& properties, float dt);
  void UpdatePASForwardAnimation(CStateManager& mgr, CAnimationController& controller, EFSMStateMsg msg,
                                 const CFSMProperties& properties, float dt);
  void UpdateMasterSlaveForwardAnimation(CStateManager& mgr, CAnimationController& controller,
                                         rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                                         const CFSMProperties& properties, float dt);
  void UpdatePASMasterSlaveForwardAnimation(CStateManager& mgr, CAnimationController& controller,
                                            rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                                            const CFSMProperties& properties, float dt);
  void UpdateTimeScaledForwardAnimation(CStateManager& mgr, CAnimationController& controller, EFSMStateMsg msg,
                                        const CFSMProperties& properties, float dt);
  void UpdateTimeScaledForwardLocomotion(CStateManager& mgr, CAnimationController& controller,
                                         rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                                         const CFSMProperties& properties, float dt);
  void UpdatePASTimeScaledForwardAnimation(CStateManager& mgr, CAnimationController& controller, EFSMStateMsg msg,
                                           const CFSMProperties& properties, float dt);
  void UpdateMasterSlaveTimeScaledForwardAnimation(CStateManager& mgr, CAnimationController& controller,
                                                   rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                                                   const CFSMProperties& properties, float dt);
  void UpdatePASMasterSlaveTimeScaledForwardAnimation(CStateManager& mgr, CAnimationController& controller,
                                                      rstl::vector< CAnimationController* >& slaves,
                                                      EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void PlayLocomotionAnimations(CStateManager& mgr, const CFSMProperties& properties,
                                CAnimationController& controller, rstl::vector< CAnimationController* >& slaves);
  void PlayTimeScaledLocomotionAnimation(CStateManager& mgr, CAnimationController& controller,
                                         rstl::vector< CAnimationController* >& slaves,
                                         const CFSMProperties& properties, const CFlyerTimeScaledLocoAnimInfo& info,
                                         float speed);
  float GetTimeScaledLocoAnimPlaybackRate(EFlyerLocoState state, float speed,
                                          const CFlyerTimeScaledLocoAnimInfo& info) const;
  NAnimationController::CAnimationInfo
  GetLocomotionAnimationInfo(EFlyerLocoState state, const CFSMProperties& properties,
                             NAnimationController::EAnimationTarget target) const;
  template < typename T >
  const NAnimationController::CAnimationInfo GetForwardLocomotionAnimationInfo(EFlyerLocoState state,
                                                                               const T& properties) const;
  template < typename T >
  const NAnimationController::CAnimationInfo
  GetMasterSlaveForwardLocomotionAnimationInfo(EFlyerLocoState state, const T& properties,
                                               NAnimationController::EAnimationTarget target) const;
  template < typename T >
  const NAnimationController::CAnimationInfo GetTimeScaledForwardLocomotionAnimationInfo(EFlyerLocoState state,
                                                                                         const T& properties) const;
  template < typename T >
  const NAnimationController::CAnimationInfo
  GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(EFlyerLocoState state, const T& properties,
                                                         NAnimationController::EAnimationTarget target) const;

private:
  float mSpeed;
  float mStateTime;
  EFlyerLocoState mState;
  int mAlternatives; // how many animations fit as well
  CForwardLocoAnimInfo mForwardInfo;
  CFlyerTimeScaledLocoAnimInfo mTimeScaledInfo;
  bool mUpdated;
};
CHECK_SIZEOF(CAnimCtrlState_FlyerLocomotion, 0x50);
