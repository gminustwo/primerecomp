#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CAnimPlaybackParms;
class CFSMProperties;
class CStateManager;
enum EFSMStateMsg : int;

// The state of a creature's animation that turns it on the spot. The names of the fields are guesses.
class CAnimState_Turn {
public:
  CAnimState_Turn();
  virtual ~CAnimState_Turn();

  void Configure(CAnimationControllerGOC& controller);
  void Reset();
  void ResetForGeneration(CAnimationControllerGOC& controller);
  void SetupTurn(const CVector3f& direction);
  void Turn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  float GetTurnAngle(const CStateManager& mgr, const CVector3f& direction) const;

  // The game inlines it.
  inline const CVector3f& GetDirection() const { return mDirection; }

private:
  CAnimationControllerGOC* AnimationController(CStateManager& mgr) const;
  void UpdateTurnAnimPlaybackParms(CStateManager& mgr, CAnimPlaybackParms& parms);
  CAnimationControllerProxy* AnimationControllerProxy(CStateManager& mgr) const;
  const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationController(const CStateManager& mgr) const;

  TUniqueId mAnimationControllerId;
  CVector3f mDirection;
  bool mTurning;
};
CHECK_SIZEOF(CAnimState_Turn, 0x20);
