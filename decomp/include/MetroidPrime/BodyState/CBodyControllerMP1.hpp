#pragma once

#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "rstl/pair.hpp"
#include "types.h"

class CActorMP1;
class CAnimDataMP1;
class CAnimPlaybackParmsMP1;
class CPASAnimParmData;
class CRandom16;
class CStateManager;

// Lets a creature's body follow commands: takes it from one body state to the next and plays the
// animations. Also knows how frozen, burning or electrocuted it is.
class CBodyControllerMP1 {
public:
  // How it turns in place: by itself, or by the animation's rotation, scaled. The names are guesses.
  enum ETurnMethod { kTM_RotateBody, kTM_ScaleAnimation };
  enum ERelativeFaceDirection { kRFD_All, kRFD_AroundUp }; // the values' names are guesses

  CBodyControllerMP1(CActorMP1& actor, float turnSpeed, CBodyStateInfoMP1::EBodyType bodyType);

  void Activate(CStateManager& mgr);
  void Update(float dt, CStateManager& mgr);
  void SetPlaybackRate(float rate) const;
  void UpdateBody(float dt, CStateManager& mgr);
  bool HasBodyState(pas::EAnimationState state) const;
  pas::EFallState GetFallState() const;
  void SetFallState(pas::EFallState state);
  void UpdateFrozenInfo(float dt, CStateManager& mgr);
  float GetPercentageFrozen() const;
  void SetLocomotionType(pas::ELocomotionType type);
  void SetTurnSpeed(float speed);
  void EnableAnimation(bool enable) const;
  void SetCurrentAnimation(const CAnimPlaybackParmsMP1& parms);
  void DisableLooping() const;
  float GetAnimTimeRemaining() const;
  float GetAnimTimeRemainingAllowIgnoreLooping() const;
  void MultiplyPlaybackRate(float rate) const;
  void SetDeltaRotation(const CQuaternion& rotation);
  void SetRelativeFaceDirection(ERelativeFaceDirection direction);
  void FaceDirection(CStateManager& mgr, const CVector3f& direction, float dt) const;
  void FaceDirection3D(CStateManager& mgr, const CVector3f& direction, const CVector3f& facing,
                       float dt) const;
  static bool HasBodyInfo(CActorMP1& actor);
  const CAnimDataMP1* GetAnimData() const;
  CPASSearchResult FindBestAnimation(const CPASAnimParmData& parms, CRandom16& random) const;
  CPASSearchResult FindFirstAnimation(const CPASAnimParmData& parms, float weight) const;
  void PlayBestAnimation(const CPASAnimParmData& parms, CRandom16& random);
  void LoopBestAnimation(const CPASAnimParmData& parms, CRandom16& random);
  void Freeze(CStateManager& mgr, float intoFreezeDur, float frozenDur, float breakoutDur);
  void BeginUnFreeze();
  void UnFreeze(CStateManager& mgr);
  void SetOnFire(CStateManager& mgr, float duration);
  void DouseFlames();
  void SetElectrocuting(CStateManager& mgr, float duration);
  void DouseElectrocuting();

  inline CActorMP1& GetOwner() const { return *mActor; }
  inline CBodyStateCmdMgrMP1& CommandMgr() { return mCommandMgr; }
  inline const CBodyStateCmdMgrMP1& GetCommandMgr() const { return mCommandMgr; }
  inline CBodyStateInfoMP1& BodyStateInfo() { return mBodyStateInfo; }
  inline const CBodyStateInfoMP1& GetBodyStateInfo() const { return mBodyStateInfo; }
  inline pas::EAnimationState GetCurrentStateId() const {
    return mBodyStateInfo.GetCurrentStateId();
  }
  inline pas::ELocomotionType GetLocomotionType() const { return mLocomotionType; }
  inline CBodyStateInfoMP1::EBodyType GetBodyType() const { return mBodyType; }
  inline int GetCurrentAnimId() const { return mCurrentAnim; }
  inline ETurnMethod GetTurnMethod() const { return mTurnMethod; }
  inline float GetTurnSpeed() const { return mTurnSpeed; }
  inline bool IsAnimationOver() const { return mAnimationOver; }
  inline bool GetIsActive() const { return mActive; }
  inline bool IsFrozen() const { return mFrozen; }
  inline bool HasBeenFrozen() const { return mHasBeenFrozen; }
  inline bool ShouldPlayDeathAnims() const { return mPlayDeathAnims; }
  inline void SetPlayDeathAnims(bool play) { mPlayDeathAnims = play; }
  inline void SetIgnoreLooping(bool ignore) { mIgnoreLooping = ignore; }
  inline bool IsOnFire() const { return mFireDur > 0.f; }
  inline bool IsElectrocuting() const { return mElectrocutionDur > 0.f; }
  inline float GetRestrictedFlyerMoveSpeed() const { return mRestrictedFlyerMoveSpeed; }
  inline int Get_x4c0() const { return x4c0_; }
  inline void SetRestrictedFlyerMoveSpeed(float speed) { mRestrictedFlyerMoveSpeed = speed; }

private:
  CActorMP1* mActor;
  CBodyStateCmdMgrMP1 mCommandMgr;
  CBodyStateInfoMP1 mBodyStateInfo;
  CQuaternion mRotation; // of this frame
  ERelativeFaceDirection mRelativeFaceDirection;
  ETurnMethod mTurnMethod;
  int x4c0_; // 0: turns toward where it moves also while it stands
  pas::ELocomotionType mLocomotionType;
  pas::EFallState mFallState;
  CBodyStateInfoMP1::EBodyType mBodyType;
  int mCurrentAnim;
  float mTurnSpeed; // degrees a second
  bool mAnimationOver : 1;
  bool mActive : 1;
  bool mFrozen : 1;
  bool mHasBeenFrozen : 1;
  bool mPlayDeathAnims : 1;
  bool mIgnoreLooping : 1; // guess
  float mIntoFreezeDur;
  float mFrozenDur;
  float mBreakoutDur;
  float mTimeFrozen;
  CVector3f mBackedUpMomentum;
  float mFireDur;
  float mElectrocutionDur;
  float mTimeOnFire;
  float mTimeElectrocuting;
  float mRestrictedFlyerMoveSpeed;

  friend struct SBodyControllerMP1Layout;
};
CHECK_SIZEOF(CBodyControllerMP1, 0x510);

struct SBodyControllerMP1Layout {
  CHECK_OFFSETOF(CBodyControllerMP1, mBodyStateInfo, 0x458);
  CHECK_OFFSETOF(CBodyControllerMP1, mRotation, 0x4a8);
  CHECK_OFFSETOF(CBodyControllerMP1, mIntoFreezeDur, 0x4dc);
  CHECK_OFFSETOF(CBodyControllerMP1, mRestrictedFlyerMoveSpeed, 0x508);
};
