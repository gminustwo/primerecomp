#pragma once

#include "types.h"

class CGrappleParametersMP1 {
public:
  inline CGrappleParametersMP1(float a, float b, float c, float d, float e, float f, float g, float h,
                               float i, float j, float k, bool lockSwingTurn)
  : x0_(a)
  , x4_(b)
  , x8_(c)
  , xc_(d)
  , x10_(e)
  , x14_(f)
  , x18_(g)
  , x1c_(h)
  , x20_(i)
  , x24_(j)
  , x28_(k)
  , mLockSwingTurn(lockSwingTurn) {}

  inline bool GetLockSwingTurn() const { return mLockSwingTurn; }

private:
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  bool mLockSwingTurn : 1;
};
CHECK_SIZEOF(CGrappleParametersMP1, 0x30);
