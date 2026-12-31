#pragma once

#include "types.h"

struct SUVElementSet;

// Constants of the particle system.
class CParticleValues {
public:
  static const double skTickPerSecond;
  static const double skTickPerSecondInv;
  static const double skTickTimePrecision; // times are rounded to a 256th of a tick
  static const double skTickTimePrecisionInv;
  static const double skSecondsToTickPrecision;
  static const float skMinScaleVal;
  static const double skAvgScaleTotalIdentityThreshold;
  static const float skPalTimeScale;
  static const float skPalTimeScaleInv;
  static const float skMinNormalizableMagSqd;
  static const float skMaxCosineAngleForCrossProduct;
  static const float skMaxCosineAngleSqForCrossProduct;
  static const float skDefaultUVs[4];
  static const float skVisorEffectParticleMinScale;
  static const float skVisorEffectParticleMaxScale;
  static const int skVisorEffectOverrideTimeTicks;
};
