#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// A gust. The names of the fields are guesses.
struct SWindExternalImpulseData {
  SWindExternalImpulseData();

  CVector3f mPosition;
  CVector3f mScale;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
};
CHECK_SIZEOF(SWindExternalImpulseData, 0x28);

// What the game tells the wind: how it blows everywhere, and up to two gusts. The names of the fields are guesses.
struct SWindExternalData {
  SWindExternalData();

  CVector3f mDirection;
  float mStrength;
  SWindExternalImpulseData mImpulses[2];
};
CHECK_SIZEOF(SWindExternalData, 0x60);
