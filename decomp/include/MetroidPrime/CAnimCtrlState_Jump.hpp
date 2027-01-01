#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CJumpCalculations.hpp"
#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimPlaybackParms;
class CAnimationController;
class CStateManager;
enum EFSMStateMsg : int;

// The part of an animation controller that jumps. The names of the fields are guesses.
class CAnimCtrlState_Jump {
public:
  enum EJumpState { // the names come from what the state machines ask
    kJS_None = -1,
    kJS_Launch,
    kJS_Arc,
    kJS_Loop,
    kJS_Land,
    kJS_4,
    kJS_Paused,
    kJS_Over
  };
  enum EJumpFlags { kJF_TakeOff = 1, kJF_OnlyFromGround = 2, kJF_LocalTarget = 4 };

  class CJumpData {
  public:
    CJumpData(const CVector3f& target, const CJumpParameters& parameters, EJumpState state, uint flags);

    CVector3f mTarget;
    CJumpParameters mParameters;
    EJumpState mState; // to begin with
    uint mFlags;
  };
  CHECK_SIZEOF(CJumpData, 0x2c);

  // Whether to turn to the target, in each of the states.
  class CRotationProperties {
  public:
    CRotationProperties(bool launch, bool arc, bool loop, bool land);

    bool mLaunch;
    bool mArc;
    bool mLoop;
    bool mLand;
  };

  class CJumpAnimationInfo {
  public:
    CJumpAnimationInfo(const NAnimationController::CAnimationInfo& launch,
                       const NAnimationController::CAnimationInfo& arc,
                       const NAnimationController::CAnimationInfo& loop,
                       const NAnimationController::CAnimationInfo& land);
    CJumpAnimationInfo(const CJumpAnimationInfo& other);
    CJumpAnimationInfo& operator=(CJumpAnimationInfo&& other);

    const NAnimationController::CAnimationInfo& GetAnimationInfoForJumpState(EJumpState state) const;

    NAnimationController::CAnimationInfo mLaunch;
    NAnimationController::CAnimationInfo mArc;
    NAnimationController::CAnimationInfo mLoop;
    NAnimationController::CAnimationInfo mLand;
  };
  CHECK_SIZEOF(CJumpAnimationInfo, 0x150);

  class CParameters {
  public:
    CParameters(CAnimationController& controller, const CJumpAnimationInfo& info,
                const CRotationProperties& rotation);

    void AddSlaveInfo(const CJumpAnimationInfo& info, const rstl::vector< CAnimationController* >& slaves);

    CAnimationController& mController;
    CJumpAnimationInfo mInfo;
    CRotationProperties mRotation;
    rstl::optional_object< CJumpAnimationInfo > mSlaveInfo;
    rstl::vector< CAnimationController* > mSlaves;
  };
  CHECK_SIZEOF(CParameters, 0x2c0);

  CAnimCtrlState_Jump();

  void Reset();
  void SetPaused(bool paused);
  rstl::single_ptr< ISlot > ConnectOnLaunchSignal(const TFunctorR< void, CStateManager& >& callback);
  void Update_EnterState(CStateManager& mgr, CParameters& parameters, CAnimationController& controller);
  bool IsOnGround(const CStateManager& mgr, const CAnimationController& controller) const;
  bool PlayLaunchAnimations(CStateManager& mgr, CParameters& parameters);
  void TakeOff(CStateManager& mgr, CParameters& parameters, EJumpState state);
  void Update(CStateManager& mgr, EFSMStateMsg msg, CParameters& parameters, float dt);
  bool CheckForLand(CStateManager& mgr, CAnimationController& controller, CParameters& parameters);
  void PlayLoopAnimations(CStateManager& mgr, CParameters& parameters);
  void ForceLand(CStateManager& mgr, CAnimationController& controller, CParameters& parameters);
  bool PlayAnimationsForJumpState(CStateManager& mgr, CParameters& parameters, EJumpState state);
  bool PlayJumpArcAnimations(CStateManager& mgr, CParameters& parameters);
  bool PlayLandAnimations(CStateManager& mgr, CParameters& parameters);
  bool PlayAnimation(CStateManager& mgr, CAnimationController& controller,
                     const NAnimationController::CAnimationInfo& info, NAnimationController::ELoopAnimation loop,
                     EJumpState state, NAnimationController::EAnimationTarget target,
                     const CVector2f& gridParameters);
  CAnimPlaybackParms GetAnimPlaybackParmsForJumpState(int anim, EJumpState state);
  void OnLaunchSignal(CStateManager& mgr);
  void SetJumpArcTimeScale(float time);
  void ExitJumpStateImmediately(CStateManager& mgr, CAnimationController& controller);

  // The game inlines these.
  inline EJumpState GetState() const { return mState; }
  inline void RequestJump(const CJumpData& data) { mRequest = data; }
  inline bool HasRequest() const { return mRequest.valid(); }
  // In the air after a jump, not only falling. The name is a guess.
  inline bool IsJumping() const { return uint(mState) <= kJS_Loop && mCurrent.mState != kJS_Loop; }

private:
  EJumpState mState;
  EJumpState mStateBeforePause;
  rstl::optional_object< CJumpData > mRequest;
  CJumpData mCurrent;
  CVector3f mLaunchVelocity;
  TSignalR< void, CStateManager& > mLaunchSignal;
  float mArcTime;
  bool mScaleArcTime;
  bool mWasOnGround;
};
CHECK_SIZEOF(CAnimCtrlState_Jump, 0xa0);
