#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// By how much a function moves a component's character this frame, on top of what its animation does. The names in it are
// guesses.
class CProceduralAnimationInfo {
public:
  enum EMode {
    kM_None = -1, // nothing from this one: ask the next
    kM_Clear,     // to where the animation puts it, at once
    kM_Snap,      // to the offset, at once
    kM_Move,      // to the offset, with a speed
  };

  inline CProceduralAnimationInfo() : mOffset(CVector3f::skZeroVector), mMode(kM_None), mSpeed(0.f), mReturnSpeed(0.f) {}
  inline CProceduralAnimationInfo(const CVector3f& offset, EMode mode, float speed, float returnSpeed)
  : mOffset(offset), mMode(mode), mSpeed(speed), mReturnSpeed(returnSpeed) {}

  inline EMode GetMode() const { return mMode; }
  inline const CVector3f& GetOffset() const { return mOffset; }
  inline float GetSpeed() const { return mSpeed; }
  inline float GetReturnSpeed() const { return mReturnSpeed; }

private:
  CVector3f mOffset;
  EMode mMode;
  float mSpeed;
  float mReturnSpeed; // once nothing asks for an offset anymore
};
CHECK_SIZEOF(CProceduralAnimationInfo, 0x18);
