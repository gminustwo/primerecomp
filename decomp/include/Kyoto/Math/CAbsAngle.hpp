#pragma once

#include "types.h"

// An angle from 0 to a full turn.
class CAbsAngle {
public:
  static inline CAbsAngle FromRadians(float radians) { return CAbsAngle(ClampRadians(radians)); }
  static inline CAbsAngle FromDegrees(float degrees) {
    return CAbsAngle(ClampRadians(degrees * (3.1415927f / 180.f)));
  }

  inline float AsRadians() const { return mRadians; }
  inline float AsDegrees() const { return mRadians * (180.f / 3.1415927f); }

private:
  explicit constexpr CAbsAngle(float radians) : mRadians(radians) {}

  static constexpr float ClampRadians(float radians) {
    const float rest = radians - float(int(radians * (1.f / 6.2831855f))) * 6.2831855f;
    return rest < 0.f ? rest + 6.2831855f : rest;
  }

  float mRadians;
};
CHECK_SIZEOF(CAbsAngle, 0x4);
