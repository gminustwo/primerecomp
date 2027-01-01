#pragma once
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CActorMP1;
class CChar;
class CStateManager;
class CStringHashedCase;

// Turns an actor's head toward the player or a place: an animation blended by a grid of two angles.
class CLookTrackingMP1 final {
public:
  // The names of the parameters are guesses.
  CLookTrackingMP1(CActorMP1& actor, float maxYaw, float maxPitch, const CStringHashedCase& anim,
                   const CStringHashedCase& yawNode, const CStringHashedCase& pitchNode,
                   const CStringHashedCase& originNode, float speed);
  virtual ~CLookTrackingMP1() {}

  CChar* Character();
  const CChar* GetCharacter() const;
  bool IsLookTracking() const;
  void StartLookTracking(bool useTargetLocation);
  void SetLookTrackingUseTargetLocation(bool use);
  void StopLookTracking();
  void StopLookTrackingImmediately();
  void UpdateLookTracking(CStateManager& mgr, float dt);
  void SetLookTrackingTargetLocation(const CVector3f& target);
  void SetCanTrackYaw(bool can);
  void SetCanTrackPitch(bool can);

private:
  CActorMP1* mActor;
  CVector3f mTargetLocation;
  rstl::optional_object< CVector3f > mLastForward;
  int mAnim;
  int mYawNode;
  int mPitchNode;
  int mOriginNode;
  CVector2f mAngles; // in degrees
  float mMaxYaw;
  float mMaxPitch;
  float mSpeed;
  bool mTracking;
  bool mStopping; // goes back to the middle first
  bool mUseTargetLocation;
  bool mCanTrackYaw;
  bool mCanTrackPitch;
};
CHECK_SIZEOF(CLookTrackingMP1, 0x58);
