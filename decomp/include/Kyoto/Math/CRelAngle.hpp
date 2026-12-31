#pragma once

#include "types.h"

class CRelAngle {
public:
  CRelAngle() = default;
  static inline CRelAngle FromRadians(float radians) { return CRelAngle(radians); }

  static inline CRelAngle FromDegrees(float degrees) {
    return CRelAngle(degrees * (3.1415927f / 180.f));
  }
  inline float AsRadians() const { return mRadians; }
  inline float AsDegrees() const { return mRadians * (180.f / 3.1415927f); }

private:
  explicit constexpr CRelAngle(float radians) : mRadians(radians) {}

  float mRadians;
};
CHECK_SIZEOF(CRelAngle, 0x4);
