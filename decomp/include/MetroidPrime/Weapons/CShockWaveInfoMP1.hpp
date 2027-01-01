#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "types.h"

// What a shock wave is made from.
class CShockWaveInfoMP1 {
public:
  CShockWaveInfoMP1()
  : x0_(8)
  , mParticleDesc(gkInvalidAssetId)
  , mInitialRadius(0.f)
  , mWidthPercent(0.f)
  , mInitialExpansionSpeed(0.f)
  , mSpeedIncrease(0.f)
  , mElectricDesc(gkInvalidAssetId)
  , mElectric2Desc(gkInvalidAssetId) {}
  CShockWaveInfoMP1(const CObjectId& particle, const CDamageInfoMP1& damage,
                    float initialExpansionSpeed, const CObjectId& electric,
                    const CObjectId& electric2, float speedIncrease = 0.f)
  : x0_(8)
  , mParticleDesc(particle)
  , mDamageInfo(damage)
  , mInitialRadius(0.f)
  , mWidthPercent(0.5f)
  , mInitialExpansionSpeed(initialExpansionSpeed)
  , mSpeedIncrease(speedIncrease)
  , mElectricDesc(electric)
  , mElectric2Desc(electric2) {}

  const CObjectId& GetParticleDescId() const { return mParticleDesc; }
  const CDamageInfoMP1& GetDamageInfo() const { return mDamageInfo; }
  float GetInitialRadius() const { return mInitialRadius; }
  float GetWidthPercent() const { return mWidthPercent; }
  float GetInitialExpansionSpeed() const { return mInitialExpansionSpeed; }
  float GetSpeedIncrease() const { return mSpeedIncrease; }
  void SetSpeedIncrease(float speed) { mSpeedIncrease = speed; }
  const CObjectId& GetElectricDescId() const { return mElectricDesc; }
  const CObjectId& GetElectric2DescId() const { return mElectric2Desc; }

private:
  uint x0_;
  CObjectId mParticleDesc;
  CDamageInfoMP1 mDamageInfo;
  float mInitialRadius;
  float mWidthPercent;
  float mInitialExpansionSpeed;
  float mSpeedIncrease;
  CObjectId mElectricDesc; // the GameCube game's weapon description
  CObjectId mElectric2Desc;
};
CHECK_SIZEOF(CShockWaveInfoMP1, 0x74);
