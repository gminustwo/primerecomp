#include "Kyoto/Particles/CParticleValues.hpp"

const double CParticleValues::skTickPerSecond = 60.0;
const double CParticleValues::skTickPerSecondInv = 1.0 / 60.0;
const double CParticleValues::skTickTimePrecision = 256.0;
const double CParticleValues::skTickTimePrecisionInv = 1.0 / 256.0;
const double CParticleValues::skSecondsToTickPrecision = 60.0 * 256.0;
const float CParticleValues::skMinScaleVal = 1.f / 1024.f;
const double CParticleValues::skAvgScaleTotalIdentityThreshold = 4.76837158203125e-07;
const float CParticleValues::skPalTimeScale = 50.f / 60.f;
const float CParticleValues::skPalTimeScaleInv = 60.f / 50.f;
const float CParticleValues::skMinNormalizableMagSqd = 1.4210854715202004e-14f;
const float CParticleValues::skMaxCosineAngleForCrossProduct = 0.9999980926513672f;
const float CParticleValues::skMaxCosineAngleSqForCrossProduct = 0.9999961853027344f;
const float CParticleValues::skDefaultUVs[4] = {0.f, 0.f, 1.f, 1.f};
const float CParticleValues::skVisorEffectParticleMinScale = 1.4f;
const float CParticleValues::skVisorEffectParticleMaxScale = 2.1f;
const int CParticleValues::skVisorEffectOverrideTimeTicks = -1;
