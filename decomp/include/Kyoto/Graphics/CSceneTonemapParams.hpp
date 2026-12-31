#pragma once

#include "Kyoto/Graphics/ExposureUsage.hpp"
#include "types.h"

struct STonemapParams;

// The exposures of a picture. The names of the fields are guesses.
class CSceneTonemapParams {
public:
  CSceneTonemapParams(); // all of them 1
  CSceneTonemapParams(const STonemapParams& params);

  float GetInverseExposure(EExposureUsage usage) const;
  float GetExposure(EExposureUsage usage) const;

private:
  float mAutoInverseExposure;
  float mAutoExposure;
  float mStaticInverseExposure;
  float mStaticExposure;
};
CHECK_SIZEOF(CSceneTonemapParams, 0x10);
