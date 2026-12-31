#pragma once

#include "Kyoto/Math/CVector3f.hpp"

class CUnitVector3f : public CVector3f {
public:
  // The three numbers are taken as they are, already of length one.
  constexpr CUnitVector3f(float x, float y, float z) : CVector3f(x, y, z) {}
  CUnitVector3f(const CVector3f& v);
  inline explicit CUnitVector3f(CInputStream& in) : CVector3f(in) { Normalize(); }

  inline CUnitVector3f operator-() const { return CUnitVector3f(-GetX(), -GetY(), -GetZ()); }
};
CHECK_SIZEOF(CUnitVector3f, 0xc);
