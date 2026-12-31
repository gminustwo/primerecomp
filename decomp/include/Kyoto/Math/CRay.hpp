#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

// A ray without an end. All of it is inlined: the names of the functions and fields are guesses.
class CRay {
public:
  inline CRay(const CVector3f& start, const CUnitVector3f& direction) : mStart(start), mDirection(direction) {}

  inline const CVector3f& GetStart() const { return mStart; }
  inline const CUnitVector3f& GetDirection() const { return mDirection; }

private:
  CVector3f mStart;
  CUnitVector3f mDirection;
};
CHECK_SIZEOF(CRay, 0x18);
