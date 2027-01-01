#include "MetroidPrime/Enemies/CMetroidDataMP1.hpp"

#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidMP1.hpp"

using namespace NTypedefToMP1Type;

const int CMetroidDataMP1::skMinProperties = 20;
const int CMetroidDataMP1::skNumProperties = 20;

CMetroidDataMP1::CMetroidDataMP1(const SLdrMetroidMP1& properties)
: mFrozenVulnerability(SLdrVulnerabilityToVulnerabilityMP1(properties.mFrozenVulnerability))
, mEnergyDrainVulnerability(SLdrVulnerabilityToVulnerabilityMP1(properties.mEnergyDrainVulnerability))
, mEnergyDrainPerSecond(properties.mEnergyDrainPerSecond)
, mMaxEnergyDrainAllowed(properties.mMaxEnergyDrainAllowed)
, mTelegraphAttackTime(properties.mTelegraphAttackTime)
, mStage2GrowthScale(properties.mStage2GrowthScale)
, mStage2GrowthEnergy(properties.mStage2GrowthEnergy)
, mExplosionGrowthEnergy(properties.mExplosionGrowthEnergy)
, mRedAnimation(SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mRedAnimation))
, mWhiteAnimation(SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mWhiteAnimation))
, mPurpleAnimation(SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPurpleAnimation))
, mYellowAnimation(SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mYellowAnimation))
, mStartsInWall(properties.x504_)
, mSparesPirates(properties.x505_)
, mChecksLineOfSight(properties.x506_)
, mRetreatsFromPlayer(properties.x507_)
, mPassesPlayerOnPlatform(properties.x508_) {}

uint CMetroidDataMP1::GetNumValidGammaModels() const {
  return mRedAnimation.valid() + mWhiteAnimation.valid() + mPurpleAnimation.valid() + mYellowAnimation.valid();
}

const rstl::optional_object< CAnimationParametersMP1 >&
CMetroidDataMP1::GetSpawnedGammaAnimParms(EGammaFlavor flavor) const {
  switch (flavor) {
  case kGF_White:
    return mWhiteAnimation;
  case kGF_Purple:
    return mPurpleAnimation;
  case kGF_Yellow:
    return mYellowAnimation;
  case kGF_Red:
  default:
    return mRedAnimation;
  }
}
