#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "types.h"

// An animation that a character plays on top of the others, and how.
class CAnimSecondaryPlaybackParms {
public:
  // The game inlines it; the parameters and the names of the fields are guesses.
  inline CAnimSecondaryPlaybackParms(int anim, bool loop, bool mirrored)
  : mAnim(anim)
  , mRate(1.f)
  , mLoop(loop)
  , mMirrored(mirrored)
  , xa_(true)
  , mHasGridParameters(false)
  , xc_(0.f)
  , mGridParameters(0.f, 0.f) {}
  inline void SetRate(float rate) { mRate = rate; }

private:
  friend class CChar;

  int mAnim;
  float mRate;
  bool mLoop;
  bool mMirrored;
  bool xa_;
  bool mHasGridParameters;
  float xc_;
  CVector2f mGridParameters;
};
CHECK_SIZEOF(CAnimSecondaryPlaybackParms, 0x18);
