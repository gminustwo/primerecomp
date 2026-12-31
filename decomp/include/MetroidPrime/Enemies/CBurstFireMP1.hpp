#pragma once

#include "rstl/reserved_vector.hpp"
#include "types.h"

class CEntityMP1;
class CStateManager;
class CVector3f;

// One way to shoot a few times in a row. The angles are places on a clock with 16 hours; the first one that is
// 0 or less ends the burst.
struct SBurst {
  int mRandomSelectionWeight; // 0 ends a table
  int mShotAngles[8];
  float mTimeToNextShot;
  float mTimeToNextShotVariance;
};
CHECK_SIZEOF(SBurst, 0x2c);

// Decides when an enemy's shots of a burst come, and how far each one misses.
class CBurstFireMP1 {
public:
  CBurstFireMP1(const SBurst** burstDefs, int firstBurstCount);

  void Start(CStateManager& mgr, CEntityMP1& entity);
  void Update(CStateManager& mgr, float dt, CEntityMP1& entity);
  void Update(); // the next shot, now
  CVector3f GetError(float horizontal, float vertical) const;
  CVector3f GetError() const;
  CVector3f GetDistanceCompensatedError(float distance, float maxErrorDistance) const;
  float GetMaxHorizontalError() const;
  float GetMaxVerticalError() const;

  // The game inlines these; the names are the GameCube game's.
  inline void SetBurstType(int type) { mBurstType = type; }
  inline int GetBurstType() const { return mBurstType; }
  inline void SetFirstBurstIndex(int index) { mFirstBurstIndex = index; }
  inline bool IsBurstSet() const { return mCurBurst != nullptr; }
  inline bool ShouldFire() const { return mShouldFire; }
  inline void SetAvoidAccuracy(bool avoid) { mAvoidAccuracy = avoid; }
  inline void SetTimeToNextShot(float time) {
    if (mTimeToNextShot > 0.f) {
      mTimeToNextShot = time;
    }
  }

private:
  int mBurstType;
  int mAngleIndex;
  float mTimeToNextShot;
  int mFirstBurstIndex;
  int mFirstBurstCounter;
  bool mShouldFire : 1;
  bool mAvoidAccuracy : 1;
  const SBurst* mCurBurst;
  rstl::reserved_vector< const SBurst*, 16 > mBurstDefs;
};
CHECK_SIZEOF(CBurstFireMP1, 0xa8);
