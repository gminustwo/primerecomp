#pragma once
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrMetroidMP1;

class CMetroidDataMP1 {
public:
  enum EGammaFlavor {
    kGF_Invalid = -1,
    kGF_Normal,
    kGF_Red,
    kGF_White,
    kGF_Purple,
    kGF_Yellow,
  };

  CMetroidDataMP1(const SLdrMetroidMP1& properties);

  const CDamageVulnerabilityMP1& GetFrozenVulnerability() const { return mFrozenVulnerability; }
  const CDamageVulnerabilityMP1& GetEnergyDrainVulnerability() const { return mEnergyDrainVulnerability; }
  float GetEnergyDrainPerSec() const { return mEnergyDrainPerSecond; }
  float GetMaxEnergyDrainAllowed() const { return mMaxEnergyDrainAllowed; }
  float GetTelegraphAttackTime() const { return mTelegraphAttackTime; }
  float GetStage2GrowthScale() const { return mStage2GrowthScale; }
  float GetStage2GrowthEnergy() const { return mStage2GrowthEnergy; }
  void SetStage2GrowthEnergy(float energy) { mStage2GrowthEnergy = energy; }
  void SetExplosionGrowthEnergy(float energy) { mExplosionGrowthEnergy = energy; }
  float GetExplosionGrowthEnergy() const { return mExplosionGrowthEnergy; }
  bool GetStartsInWall() const { return mStartsInWall; }
  void SetStartsInWall(bool v) { mStartsInWall = v; }
  // Remastered's own; the names are guesses.
  bool SparesPirates() const { return mSparesPirates; }
  bool ChecksLineOfSight() const { return mChecksLineOfSight; }
  bool RetreatsFromPlayer() const { return mRetreatsFromPlayer; }
  bool PassesPlayerOnPlatform() const { return mPassesPlayerOnPlatform; }

  uint GetNumValidGammaModels() const;
  const rstl::optional_object< CAnimationParametersMP1 >& GetSpawnedGammaAnimParms(EGammaFlavor flavor) const;

  static const int skMinProperties;
  static const int skNumProperties;

private:
  CDamageVulnerabilityMP1 mFrozenVulnerability;
  CDamageVulnerabilityMP1 mEnergyDrainVulnerability;
  float mEnergyDrainPerSecond;
  float mMaxEnergyDrainAllowed;
  float mTelegraphAttackTime;
  float mStage2GrowthScale;
  float mStage2GrowthEnergy;
  float mExplosionGrowthEnergy;
  rstl::optional_object< CAnimationParametersMP1 > mRedAnimation;
  rstl::optional_object< CAnimationParametersMP1 > mWhiteAnimation;
  rstl::optional_object< CAnimationParametersMP1 > mPurpleAnimation;
  rstl::optional_object< CAnimationParametersMP1 > mYellowAnimation;
  bool mStartsInWall : 1;
  bool mSparesPirates : 1; // the last four came with Remastered
  bool mChecksLineOfSight : 1;
  bool mRetreatsFromPlayer : 1;
  bool mPassesPlayerOnPlatform : 1;
};
CHECK_SIZEOF(CMetroidDataMP1, 0x1fc);
