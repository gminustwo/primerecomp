#pragma once

#include "types.h"

// Which animation a character stops, and how. Only what the animation controllers use; the names of the fields and of
// the enum are guesses.
class CAnimStopParms {
public:
  enum EStop { kS_0, kS_1 };

  inline CAnimStopParms(int anim, EStop stop) : mAnim(anim), mForAll(stop != kS_0), mNow(false) {}

  inline CAnimStopParms(int anim, bool forAll, bool now) : mAnim(anim), mForAll(forAll), mNow(now) {}

  inline void SetAnim(int anim) { mAnim = anim; }
  inline int GetAnim() const { return mAnim; }
  inline bool IsForAll() const { return mForAll; }
  inline bool IsNow() const { return mNow; }

private:
  int mAnim;
  bool mForAll; // in every channel, not only the first that plays it
  bool mNow;    // without fading out
};
CHECK_SIZEOF(CAnimStopParms, 0x8);
