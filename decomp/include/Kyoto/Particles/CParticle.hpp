#pragma once

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

namespace NParticle {

// One particle. The names are the GameCube game's where they fit.
class CParticle {
public:
  int mStartTime; // in ticks
  int mEndTime;
  CVector3f mPos;
  CVector3f mPrevPos;
  CVector3f mVel;
  float mLineLengthOrSize;
  float mSecondarySize;
  float mLineWidthOrRota;
  CColor4f16 mColor;
};
CHECK_SIZEOF(CParticle, 0x40);

} // namespace NParticle
