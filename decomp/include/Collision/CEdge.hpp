#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Two points of a surface: what a contact with an edge gives.
class CEdge {
public:
  inline CEdge(const CVector3f& start, const CVector3f& end) : mStart(start), mEnd(end) {}

  inline const CVector3f& GetStart() const { return mStart; }
  inline const CVector3f& GetEnd() const { return mEnd; }
  inline CVector3f GetBackward() const { return mStart - mEnd; } // guess

private:
  CVector3f mStart;
  CVector3f mEnd;
};
CHECK_SIZEOF(CEdge, 0x18);
