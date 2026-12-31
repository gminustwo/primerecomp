#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "types.h"

// How a CElectricBeamProjectileMP1 looks and reaches. The names are from the GameCube game's SElectricBeamInfo.
class CElectricBeamInfoMP1 {
public:
  inline CElectricBeamInfoMP1(const TToken< CElectricDescription >& electric,
                              const TToken< CParticleElectric2Description >& electric2, float maxLength, float radius,
                              float travelSpeed, const CObjectId& particle, float fadeSpeed, float damageInterval)
  : mElectric(electric)
  , mElectric2(electric2)
  , mMaxLength(maxLength)
  , mRadius(radius)
  , mTravelSpeed(travelSpeed)
  , mParticleId(particle)
  , mFadeSpeed(fadeSpeed)
  , mDamageInterval(damageInterval) {}

  inline const TToken< CElectricDescription >& GetElectric() const { return mElectric; }
  inline const TToken< CParticleElectric2Description >& GetElectric2() const { return mElectric2; }
  inline float GetMaxLength() const { return mMaxLength; }
  inline float GetRadius() const { return mRadius; }
  inline float GetTravelSpeed() const { return mTravelSpeed; }
  inline const CObjectId& GetParticleId() const { return mParticleId; }
  inline float GetFadeSpeed() const { return mFadeSpeed; }
  inline float GetDamageInterval() const { return mDamageInterval; }

private:
  TToken< CElectricDescription > mElectric; // one of the two
  TToken< CParticleElectric2Description > mElectric2;
  float mMaxLength;
  float mRadius;
  float mTravelSpeed;
  CObjectId mParticleId; // where the beam ends
  float mFadeSpeed;
  float mDamageInterval;
};
CHECK_SIZEOF(CElectricBeamInfoMP1, 0x48);
