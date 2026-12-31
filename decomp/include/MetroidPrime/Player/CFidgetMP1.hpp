#pragma once

#include "MetroidPrime/Weapons/GunController/SamusGun.hpp"
#include "types.h"

class CEntityMP1;
class CStateManager;

// When Samus plays with her gun or lowers it because nothing happens.
class CFidgetMP1 {
public:
  enum EState {
    kS_NoFidget,
    kS_MinorFidget,
    kS_MajorFidget,
    kS_HolsterBeam,
    kS_StillMinorFidget,
    kS_StillMajorFidget,
    kS_StillHolsterBeam,
    kS_Loading
  };

  CFidgetMP1();

  EState Update(int fireButtonStates, bool bobbing, bool inStrikeCooldown, float dt,
                CStateManager& mgr, CEntityMP1& entity);
  void ResetAll();
  void ResetMinor();

  inline EState GetState() const { return mState; }
  inline SamusGun::EFidgetType GetType() const { return mType; }
  inline int GetAnimSet() const { return mAnimSet; }
  inline void DoneLoading() { mLoading = false; }

private:
  EState mState;
  SamusGun::EFidgetType mType;
  int mDelayTriggerBits;
  int mAnimSet;
  int mDelayTimerEnableBits;
  float mTimeSinceFire;
  float mTimeSinceStrikeCooldown;
  float mTimeSinceUnmorph;
  float mTimeSinceBobbing;
  float mMinorDelayTimer;
  float mMajorDelayTimer;
  float mHolsterTimeSinceFire;
  float mTimeUntilHolster;
  bool mLoading : 1;
};
CHECK_SIZEOF(CFidgetMP1, 0x38);
