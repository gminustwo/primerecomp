#pragma once

#include "Kyoto/Math/CVector3f.hpp"

// A plane whose normal is one of the axes, or its opposite.
class CAAPlane {
public:
  enum ENormalDirection { kND_Positive, kND_Negative };

  CAAPlane(int axis, float constant, ENormalDirection direction);

  // Fraction of the way from start to end, 1 when the segment is parallel to the plane.
  float ClipLineSegment(const CVector3f& start, const CVector3f& end) const;
  CVector3f ClipLineSegmentVector(const CVector3f& start, const CVector3f& end) const;

  inline float GetHeight(const CVector3f& point) const {
    return point.GetPtr()[mAxis] * mSign - mConstant;
  }

  // Name is a guess: always inlined.
  inline bool IsInFront(const CVector3f& point) const {
    return point.GetPtr()[mAxis] * mSign >= mConstant;
  }

private:
  int mAxis;
  float mConstant;
  float mSign;
};
CHECK_SIZEOF(CAAPlane, 0xc);
