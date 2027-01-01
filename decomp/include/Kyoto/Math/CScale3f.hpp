#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CScale3f {
public:
  constexpr CScale3f(float x, float y, float z) : mX(x), mY(y), mZ(z) {}

  bool IsUniform() const;

  explicit inline CScale3f(const CVector3f& v) : mX(v.GetX()), mY(v.GetY()), mZ(v.GetZ()) {}

  inline const CVector3f& AsVector() const { return reinterpret_cast< const CVector3f& >(*this); } // guess
  inline float GetX() const { return mX; }
  inline float GetY() const { return mY; }
  inline float GetZ() const { return mZ; }

private:
  float mX;
  float mY;
  float mZ;
};
CHECK_SIZEOF(CScale3f, 0xc);

bool close_enough(const CScale3f& a, const CScale3f& b, float epsilon);
