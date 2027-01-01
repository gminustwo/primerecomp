#pragma once

#include "types.h"

class CTransform4f;

namespace NMaterialRainMPT {
// How wet a material looks. The fields' names are guesses.
struct SRainMaterialParams {
  float mIntensity;
  float x4_;     // how far the drops of the present step have come in
  int x8_;      // set when the arm has turned over to the other side, or back
  bool xc_;     // the drops are all there
  int mStep;    // how far the arm points up or down, in steps
  float mRotation[3][3];
  float mTime;  // since the last change of step

  inline SRainMaterialParams()
  : mIntensity(0.f)
  , x4_(0.f)
  , x8_(0)
  , xc_(false)
  , mStep(0)
  , mRotation{{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}}
  , mTime(0.f) {}
};
CHECK_SIZEOF(SRainMaterialParams, 0x3c);

void update_rain_params(bool raining, bool follow, float dt, const CTransform4f& xf,
                        SRainMaterialParams& params);
void clear_rain_intensity(SRainMaterialParams& params);
} // namespace NMaterialRainMPT
