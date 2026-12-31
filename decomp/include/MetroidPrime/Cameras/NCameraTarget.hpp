#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "types.h"

class CGameCamera;
class CStateManager;
class CTransform4f;
class ICameraTargetGOC;
struct SLdrLookAtOffset;

namespace NCameraTarget {

enum EIncludePlatformMotion : int {
  kIPM_No, // the names are guesses
  kIPM_Yes,
};

enum EIncludeVerticalMovement : int {
  kIVM_No,
  kIVM_Yes,
};

// The names are guesses.
enum ELookAtType : int {
  kLAT_Position,
  kLAT_PositionWithFlags,
  kLAT_BoundsCenter,
  kLAT_Transform,
  kLAT_Orbit,
  kLAT_HalfwayToOrbit,
  kLAT_EntityOrigin,
};

// How a target has moved: this frame, and its turns over the last five. "Own" is without what the
// platform it stands on does. The names are guesses.
class CTargetMotion {
public:
  CTargetMotion(const CTransform4f& xf);

  void Update(const ICameraTargetGOC& target, const CStateManager& mgr, float dt);
  float GetWeightedLateralAngularVelocity(EIncludePlatformMotion platform) const;
  float GetWeightedAngularVelocity(EIncludePlatformMotion platform) const;

  inline const CVector3f& GetPosition() const { return mPosition; }
  inline const CVector3f& GetVelocity() const { return mVelocity; }
  inline const CVector3f& GetDisplacement(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mDisplacement : mOwnDisplacement;
  }
  inline const CVector3f& GetVelocity(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mVelocity : mOwnVelocity;
  }
  inline const CVector3f& GetDirection(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mDirection : mOwnDirection;
  }
  inline const CVector3f& GetLateralDirection(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mLateralDirection : mOwnLateralDirection;
  }
  inline const CVector3f& GetLastDirection(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mLastDirection : mOwnLastDirection;
  }
  inline const CVector3f& GetLastLateralDirection(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mLastLateralDirection : mOwnLastLateralDirection;
  }
  inline float GetSpeed(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mSpeed : mOwnSpeed;
  }
  inline float GetLateralSpeed(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mLateralSpeed : mOwnLateralSpeed;
  }
  inline float GetTurn(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mTurn : mOwnTurn;
  }
  inline float GetLateralTurn(EIncludePlatformMotion platform) const {
    return platform == kIPM_Yes ? mLateralTurn : mOwnLateralTurn;
  }
  inline const CVector3f& GetPlatformDisplacement() const { return mPlatformDisplacement; }
  inline const CVector3f& GetSurfaceDisplacement() const { return mSurfaceDisplacement; }
  inline const CVector3f& GetMovementHeading() const { return mMovementHeading; }
  inline float GetGroundHeight() const { return mGroundHeight; }
  inline float GetLowestHeight() const { return mLowestHeight; }
  inline float GetGroundHeightChange() const { return mGroundHeightChange; }
  inline bool IsOnGround() const { return mOnGround; }

private:
  // The last turns, newest first, and how much each counts.
  struct STurnHistory {
    inline STurnHistory();
    inline float GetWeightedAverage() const;

    rstl::reserved_circular_buffer< float, 5 > mTurns;
    float mWeights[5];
  };

  inline void UpdateDirection(const CVector3f& velocity, float dt, const CVector3f& last, CVector3f& direction,
                              CVector3f& lateralDirection, CVector3f& lastDirection,
                              CVector3f& lastLateralDirection, float& speed, float& lateralSpeed,
                              float& turn, float& lateralTurn, float& lateralDistance);

  CVector3f mPosition;
  CVector3f mDisplacement;
  CVector3f mVelocity;
  CVector3f mPlatformDisplacement;
  CVector3f mOwnDisplacement;
  CVector3f mOwnVelocity;
  CVector3f mSurfaceDisplacement; // along the target's own floor, if its input drove it
  CVector3f mMovementHeading;     // where that went last
  float mGroundHeight;
  float mLowestHeight; // since it left the ground
  float mGroundHeightChange;
  bool mOnGround;
  CVector3f mDirection;
  CVector3f mOwnDirection;
  CVector3f mLateralDirection;
  CVector3f mOwnLateralDirection;
  CVector3f mLastDirection; // these stay when it stops
  CVector3f mOwnLastDirection;
  CVector3f mLastLateralDirection;
  CVector3f mOwnLastLateralDirection;
  float mSpeed;
  float mOwnSpeed;
  float mLateralSpeed;
  float mOwnLateralSpeed;
  float mTurn; // since the last frame, in degrees
  float mLateralTurn;
  float mOwnTurn;
  float mOwnLateralTurn;
  float mLateralDistance;
  float mOwnLateralDistance;
  STurnHistory mTurnHistory; // never filled: the next but one gets both kinds
  STurnHistory mLateralTurnHistory;
  STurnHistory mOwnTurnHistory;
  STurnHistory mOwnLateralTurnHistory;

  friend struct STargetMotionLayout;
};
CHECK_SIZEOF(CTargetMotion, 0x1f8);

struct STargetMotionLayout {
  CHECK_OFFSETOF(CTargetMotion, mMovementHeading, 0x54);
  CHECK_OFFSETOF(CTargetMotion, mOnGround, 0x6c);
  CHECK_OFFSETOF(CTargetMotion, mSpeed, 0xd0);
  CHECK_OFFSETOF(CTargetMotion, mLateralDistance, 0xf0);
  CHECK_OFFSETOF(CTargetMotion, mTurnHistory, 0xf8);
  CHECK_OFFSETOF(CTargetMotion, mLateralTurnHistory, 0x138);
};

CVector3f get_target_look_at(CStateManager& mgr, const CGameCamera& camera, TUniqueId target,
                             ELookAtType type);
CVector3f get_look_at_offset_at_speed(const SLdrLookAtOffset& offset, float speed);

} // namespace NCameraTarget
