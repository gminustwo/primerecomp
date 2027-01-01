#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CJumpCalculations.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAnimPlaybackParms;
class CAnimationController;
class CStateManager;
class CTransform4f;
enum EFSMStateMsg : int;

// The part of an animation controller that jumps from wall to wall. The names of the fields and enum values are
// guesses.
class CAnimCtrlState_ParkourJump {
public:
  enum EParkourJumpState {
    kPJS_None = -1,
    kPJS_GroundLaunch,
    kPJS_GroundToWallArc,
    kPJS_GroundToWallLoop,
    kPJS_WallLand,
    kPJS_WallLaunch,
    kPJS_WallToGroundArc,
    kPJS_WallToGroundLoop,
    kPJS_GroundLand,
    kPJS_WallToWallArc,
    kPJS_WallToWallLoop,
    kPJS_WallToWallInitialLaunch,
    kPJS_WallToWallRepeatLaunch,
    kPJS_WallToWallLand,
    kPJS_Over
  };
  enum EJumpDirection { kJD_1 = 1, kJD_2 };
  typedef TFunctorR< void, CStateManager&, TUniqueId&, bool& > TParkourPointCallback;

  class CParkourJumpData {
  public:
    CParkourJumpData(TUniqueId target, const CJumpParameters& parameters, float wallToWallHeight, bool exit);

    void UpdateIdAndExitFlag(TUniqueId target, bool exit);

    TUniqueId mTarget;
    CJumpParameters mParameters;
    float mWallToWallHeight; // above the higher end, for jumps from wall to wall
    bool mExit;              // the target is on the ground
  };
  CHECK_SIZEOF(CParkourJumpData, 0x24);

  class CParkourJumpAnimationInfo {
  public:
    CParkourJumpAnimationInfo(const NAnimationController::CAnimationInfo& groundLaunch,
                              const NAnimationController::CAnimationInfo& groundToWallArc,
                              const NAnimationController::CAnimationInfo& groundToWallLoop,
                              const NAnimationController::CAnimationInfo& wallLand,
                              const NAnimationController::CAnimationInfo& wallLaunch,
                              const NAnimationController::CAnimationInfo& wallToGroundArc,
                              const NAnimationController::CAnimationInfo& wallToGroundLoop,
                              const NAnimationController::CAnimationInfo& groundLand,
                              const NAnimationController::CAnimationInfo& wallToWallArc,
                              const NAnimationController::CAnimationInfo& wallToWallLoop,
                              const NAnimationController::CAnimationInfo& wallToWallInitialLaunch,
                              const NAnimationController::CAnimationInfo& wallToWallRepeatLaunch,
                              const NAnimationController::CAnimationInfo& wallToWallLand);
    CParkourJumpAnimationInfo(const CParkourJumpAnimationInfo& other);

    const NAnimationController::CAnimationInfo& GetAnimationInfoForJumpState(EParkourJumpState state) const;

    NAnimationController::CAnimationInfo mGroundLaunch;
    NAnimationController::CAnimationInfo mGroundToWallArc;
    NAnimationController::CAnimationInfo mGroundToWallLoop;
    NAnimationController::CAnimationInfo mWallLand;
    NAnimationController::CAnimationInfo mWallLaunch;
    NAnimationController::CAnimationInfo mWallToGroundArc;
    NAnimationController::CAnimationInfo mWallToGroundLoop;
    NAnimationController::CAnimationInfo mGroundLand;
    NAnimationController::CAnimationInfo mWallToWallArc;
    NAnimationController::CAnimationInfo mWallToWallLoop;
    NAnimationController::CAnimationInfo mWallToWallInitialLaunch;
    NAnimationController::CAnimationInfo mWallToWallRepeatLaunch;
    NAnimationController::CAnimationInfo mWallToWallLand;
  };
  CHECK_SIZEOF(CParkourJumpAnimationInfo, 0x444);

  class CUpdateParameters {
  public:
    CUpdateParameters(CAnimationController& controller, const CParkourJumpAnimationInfo& info);

    CAnimationController& mController;
    CParkourJumpAnimationInfo mInfo;
  };
  CHECK_SIZEOF(CUpdateParameters, 0x450);

  void Reset();
  void Update(CStateManager& mgr, EFSMStateMsg msg, CUpdateParameters& parameters, float dt);
  void Update_EnterState(CStateManager& mgr, CUpdateParameters& parameters, CAnimationController& controller);
  void TakeOff(CStateManager& mgr, CUpdateParameters& parameters, const CJumpParameters& jump,
               EParkourJumpState state);
  rstl::optional_object< CVector3f > GetTargetPosition(const CStateManager& mgr) const;
  bool CheckForWallLand(CStateManager& mgr, CUpdateParameters& parameters, EParkourJumpState state);
  void PlayGroundToWallLoopAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  bool CheckForLand(CStateManager& mgr, CAnimationController& controller, CUpdateParameters& parameters);
  void AdvanceTarget(CStateManager& mgr);
  void PlayWallLaunchAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void CalculateNextJumpDirection(const CStateManager& mgr, const CTransform4f& xf);
  void PlayWallToWallInitialLaunchAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void ForceLand(CStateManager& mgr, CAnimationController& controller);
  void PlayWallToGroundLoopAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void PlayWallToWallRepeatLaunchAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  bool IsOnGround(const CStateManager& mgr, const CAnimationController& controller) const;
  bool IsOnWall(const CStateManager& mgr, const CAnimationController& controller) const;
  void ConnectParkourPointCallback(const TParkourPointCallback& callback);
  void PlayGroundLaunchAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  bool PlayAnimationsForJumpState(CStateManager& mgr, CUpdateParameters& parameters, EParkourJumpState state);
  bool PlayGroundToWallArcAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void PlayWallLandAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void SetGridParamsForWallLand(const CStateManager& mgr, CAnimationController& controller);
  void SetGridParamsForWallLaunch(CAnimationController& controller);
  bool PlayWallToGroundArcAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void PlayGroundLandAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void PlayWallToWallArcAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void PlayWallToWallLoopAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  void PlayWallToWallLandAnimations(CStateManager& mgr, CUpdateParameters& parameters);
  bool PlayAnimation(CStateManager& mgr, CAnimationController& controller,
                     const NAnimationController::CAnimationInfo& info, NAnimationController::ELoopAnimation loop,
                     EParkourJumpState state, const CVector2f& gridParameters);
  CAnimPlaybackParms GetAnimPlaybackParmsForJumpState(int anim, EParkourJumpState state);
  void ExitJumpStateImmediately(CStateManager& mgr, CAnimationController& controller);
  rstl::optional_object< CTransform4f > GetTargetTransform(const CStateManager& mgr) const;

  // The game inlines these; the names are guesses.
  inline EParkourJumpState GetState() const { return mState; }
  inline EJumpDirection GetJumpDirection() const { return mJumpDirection; } // the name is a guess
  inline bool IsJumping() const { return mState >= 0 && mState != kPJS_Over && mState != kPJS_GroundLand; }
  inline void RequestJump(const CParkourJumpData& data) { mRequest = data; }

private:
  EParkourJumpState mState = kPJS_None;
  rstl::optional_object< CParkourJumpData > mRequest;
  CParkourJumpData mCurrent = CParkourJumpData(kInvalidUniqueId, CJumpParameters(), 0.f, false);
  TParkourPointCallback mGetNextPoint;
  TUniqueId x70_ = kInvalidUniqueId;
  bool x74_ = false;
  CVector3f mLaunchVelocity = CVector3f::skZeroVector;
  CVector3f mDirection = CVector3f::skForwardVector; // to the target
  float mGridAngle = 30.f;
  float x94_ = 0.25f;
  EJumpDirection mJumpDirection = kJD_2;
  bool mWasOnGround = false;
  bool mRestoreGravity = true;
};
CHECK_SIZEOF(CAnimCtrlState_ParkourJump, 0xa0);
