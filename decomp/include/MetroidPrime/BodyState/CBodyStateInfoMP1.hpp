#pragma once

#include "Kyoto/Animation/CharacterCommon.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/map.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CActorMP1;
class CAdditiveBodyStateMP1;
class CBodyControllerMP1;

// The body states a creature has: those its animation database knows.
class CBodyStateInfoMP1 {
public:
  // The names are the GameCube game's; the fifth and the last are known from what they make.
  enum EBodyType {
    kBT_Invalid,
    kBT_BiPedal,
    kBT_Restricted,
    kBT_Flyer,
    kBT_Pitchable,
    kBT_Floater,
    kBT_WallWalker,
    kBT_AiMovedFlyer
  };

  CBodyStateInfoMP1(CActorMP1& actor, EBodyType type);
  ~CBodyStateInfoMP1();

  void SetState(pas::EAnimationState state);
  const CBodyStateMP1* GetCurrentState() const;
  CBodyStateMP1* GetCurrentState();
  bool ApplyHeadTracking() const;
  void SetAdditiveState(pas::EAnimationState state);
  const CAdditiveBodyStateMP1* GetCurrentAdditiveState() const;
  CAdditiveBodyStateMP1* CurrentAdditiveState();
  float GetMaxSpeed() const;
  float GetLocomotionSpeed(pas::ELocomotionAnim anim) const;

  inline void SetBodyController(CBodyControllerMP1* controller) { mBodyController = controller; }
  inline const float& GetMaximumPitch() const { return mMaximumPitch; }
  inline void SetMaximumPitch(float pitch) { mMaximumPitch = pitch; }
  inline bool GetLocoAnimChangeAtEndOfAnimOnly() const { return mLocoAnimChangeAtEndOfAnimOnly; }
  inline void SetLocoAnimChangeAtEndOfAnimOnly(bool set) { mLocoAnimChangeAtEndOfAnimOnly = set; }
  inline pas::EAnimationState GetCurrentStateId() const { return mState; }
  inline pas::EAnimationState GetCurrentAdditiveStateId() const { return mAdditiveState; }

private:
  CBodyStateMP1* SetupBiPedalBodyStates(uint state, CActorMP1& actor) const;
  CBodyStateMP1* SetupRestrictedBodyStates(uint state, CActorMP1& actor) const;
  CBodyStateMP1* SetupFlyerBodyStates(uint state, CActorMP1& actor) const;
  CBodyStateMP1* SetupPitchableFlyerBodyStates(uint state, CActorMP1& actor) const;
  CBodyStateMP1* SetupWallWalkerBodyStates(uint state, CActorMP1& actor) const;
  CBodyStateMP1* SetupAiMovedFlyerBodyStates(uint state, CActorMP1& actor) const;
  CBodyStateMP1* SetupFloaterBodyStates(uint state, CActorMP1& actor) const;

  rstl::map< uint, CBodyStateMP1* > mStates; // by the EAnimationState
  pas::EAnimationState mState;
  CBodyControllerMP1* mBodyController;
  rstl::vector< rstl::pair< pas::EAnimationState, rstl::auto_ptr< CAdditiveBodyStateMP1 > > >
      mAdditiveStates;
  pas::EAnimationState mAdditiveState;
  float mMaximumPitch;
  bool mLocoAnimChangeAtEndOfAnimOnly : 1;

  friend struct SBodyStateInfoMP1Layout;
};
CHECK_SIZEOF(CBodyStateInfoMP1, 0x50);
typedef rstl::map< uint, CBodyStateMP1* > TBodyStates;
CHECK_SIZEOF(TBodyStates::node, 0x30);

struct SBodyStateInfoMP1Layout {
  CHECK_OFFSETOF(CBodyStateInfoMP1, mBodyController, 0x28);
  CHECK_OFFSETOF(CBodyStateInfoMP1, mAdditiveState, 0x40);
};
