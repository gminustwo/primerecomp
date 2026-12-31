#include "MetroidPrime/Player/CFidgetMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

// How long until the next one; the names are guesses.
static float sMinorDelay = 20.f;
static float sMajorDelay = 20.f;

CFidgetMP1::CFidgetMP1()
: mState(kS_NoFidget)
, mType(SamusGun::kFT_Invalid)
, mDelayTriggerBits(0)
, mAnimSet(-1)
, mDelayTimerEnableBits(3)
, mTimeSinceFire(0.f)
, mTimeSinceStrikeCooldown(0.f)
, mTimeSinceUnmorph(0.f)
, mTimeSinceBobbing(0.f)
, mMinorDelayTimer(0.f)
, mMajorDelayTimer(0.f)
, mHolsterTimeSinceFire(0.f)
, mTimeUntilHolster(105.f)
, mLoading(false) {}

void CFidgetMP1::ResetAll() {
  mState = kS_NoFidget;
  mType = SamusGun::kFT_Invalid;
  mDelayTriggerBits = 0;
  mAnimSet = -1;
  mDelayTimerEnableBits = 3;
  mTimeSinceFire = 0.f;
  mTimeSinceStrikeCooldown = 0.f;
  mTimeSinceUnmorph = 0.f;
  mMinorDelayTimer = 0.f;
  mMajorDelayTimer = 0.f;
  mHolsterTimeSinceFire = 0.f;
  mLoading = false;
}

void CFidgetMP1::ResetMinor() { mState = kS_NoFidget; }

CFidgetMP1::EState CFidgetMP1::Update(int fireButtonStates, bool bobbing, bool inStrikeCooldown, float dt,
                                      CStateManager& mgr, CEntityMP1& entity) {
  const CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  switch (mState) {
  case kS_NoFidget:
    break;
  case kS_MinorFidget:
    return mLoading ? kS_Loading : kS_StillMinorFidget;
  case kS_MajorFidget:
    return mLoading ? kS_Loading : kS_StillMajorFidget;
  case kS_HolsterBeam:
    return mLoading ? kS_Loading : kS_StillHolsterBeam;
  default:
    mState = kS_NoFidget;
    break;
  }

  if (fireButtonStates != 0) {
    mTimeSinceFire = 0.f;
    mHolsterTimeSinceFire = 0.f;
  } else {
    if (mTimeSinceFire < 6.f) {
      mTimeSinceFire += dt;
    }
    if (mHolsterTimeSinceFire < mTimeUntilHolster + 1.f) {
      mHolsterTimeSinceFire += dt;
    }
  }
  if (inStrikeCooldown) {
    mTimeSinceStrikeCooldown = 0.f;
  } else if (mTimeSinceStrikeCooldown < 11.f) {
    mTimeSinceStrikeCooldown += dt;
  }
  if (player->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
    mTimeSinceUnmorph = 0.f;
  } else if (mTimeSinceUnmorph < 21.f) {
    mTimeSinceUnmorph += dt;
  }
  if (bobbing) {
    mTimeSinceBobbing = 0.f;
  } else if (mTimeSinceBobbing < 21.f) {
    mTimeSinceBobbing += dt;
  }

  bool minor = false;
  if (mDelayTimerEnableBits & 1) {
    mMinorDelayTimer += dt;
    if (mMinorDelayTimer > sMinorDelay) {
      minor = true;
      mMinorDelayTimer = 0.f;
    }
  }
  bool major = false;
  if (mDelayTimerEnableBits & 2) {
    mMajorDelayTimer += dt;
    if (mMajorDelayTimer > sMajorDelay) {
      major = true;
      mMajorDelayTimer = 0.f;
    }
  }

  if (mHolsterTimeSinceFire > mTimeUntilHolster) {
    mState = kS_HolsterBeam;
    mType = SamusGun::kFT_Minor;
    mLoading = true;
    mAnimSet = 0;
    return mState;
  }
  if (mTimeSinceStrikeCooldown > 10.f && mTimeSinceUnmorph > 20.f && mTimeSinceBobbing > 20.f) {
    if (minor) {
      mDelayTriggerBits |= 1;
    } else if (major) {
      mDelayTriggerBits |= 2;
    }
  }

  if ((mDelayTriggerBits & 3) == 3) {
    mState = entity.Area()->Random().Next() % 100 <= 50 ? kS_MinorFidget : kS_MajorFidget;
  } else if (mDelayTriggerBits & 1) {
    mState = kS_MinorFidget;
  } else if (mDelayTriggerBits & 2) {
    mState = kS_MajorFidget;
  } else {
    mState = kS_NoFidget;
  }
  switch (mState) {
  case kS_MinorFidget:
    mLoading = true;
    mDelayTimerEnableBits = 2;
    mDelayTriggerBits &= ~1;
    sMinorDelay = entity.Area()->Random().RangeF(20.f, 29.f);
    mType = SamusGun::kFT_Minor;
    mAnimSet = entity.Area()->Random().RangeI(0, 4);
    break;
  case kS_MajorFidget:
    mLoading = true;
    mDelayTimerEnableBits = 1;
    mDelayTriggerBits &= ~2;
    sMajorDelay = entity.Area()->Random().RangeF(20.f, 30.f);
    mType = SamusGun::kFT_Major;
    mAnimSet = entity.Area()->Random().RangeI(0, 5);
    break;
  default:
    break;
  }
  return mState;
}
