#include "MetroidPrime/Enemies/CBurstFireMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "rstl/algorithm.hpp"

CBurstFireMP1::CBurstFireMP1(const SBurst** burstDefs, int firstBurstCount)
: mBurstType(-1)
, mAngleIndex(-1)
, mTimeToNextShot(0.f)
, mFirstBurstIndex(0)
, mFirstBurstCounter(firstBurstCount)
, mShouldFire(false)
, mAvoidAccuracy(false)
, mCurBurst(nullptr) {
  while (*burstDefs != nullptr) {
    mBurstDefs.push_back(*burstDefs);
    ++burstDefs;
  }
}

void CBurstFireMP1::Start(CStateManager&, CEntityMP1& entity) {
  const SBurst* const bursts = mBurstDefs[mBurstType];
  int index = -1;
  if (mFirstBurstCounter-- > 0) {
    index = rstl::max_val(mFirstBurstIndex, 0);
  } else {
    const int random = entity.Area()->Random().RangeI(0, 100);
    int sum = 0;
    do {
      ++index;
      const int weight = bursts[index].mRandomSelectionWeight;
      if (weight == 0) {
        sum = 100;
        --index;
      }
      sum += weight;
    } while (random > sum);
  }
  mCurBurst = &bursts[index];
  mAngleIndex = -1;
  mTimeToNextShot = 0.f;
  mShouldFire = false;
}

void CBurstFireMP1::Update(CStateManager&, float dt, CEntityMP1& entity) {
  mShouldFire = false;
  if (mCurBurst == nullptr) {
    return;
  }
  mTimeToNextShot -= dt;
  if (mTimeToNextShot < 0.f) {
    ++mAngleIndex;
    if (mCurBurst->mShotAngles[mAngleIndex] > 0) {
      mShouldFire = true;
      mTimeToNextShot = mCurBurst->mTimeToNextShot;
      const float variance = mCurBurst->mTimeToNextShotVariance;
      mTimeToNextShot += (entity.Area()->Random().Float() - 0.5f) * variance;
    } else {
      mCurBurst = nullptr;
    }
  }
}

void CBurstFireMP1::Update() {
  mShouldFire = false;
  if (mCurBurst == nullptr) {
    return;
  }
  ++mAngleIndex;
  mShouldFire = true;
  if (mCurBurst->mShotAngles[mAngleIndex] < 0) {
    mAngleIndex = 0;
  }
}

CVector3f CBurstFireMP1::GetError(float horizontal, float vertical) const {
  CVector3f result = CVector3f::skZeroVector;
  if (mShouldFire && mCurBurst != nullptr) {
    int shot = mCurBurst->mShotAngles[mAngleIndex];
    if (mAvoidAccuracy && (shot == 4 || shot == 12)) {
      shot = mCurBurst->mShotAngles[mAngleIndex > 0 ? mAngleIndex - 1 : mAngleIndex + 1];
    }
    if (shot > 0) {
      const float angle = shot * (-22.5f * (CMath::skPi / 180.f));
      result.SetX(-CMath::FastCosR(angle) * horizontal);
      result.SetY(CMath::FastSinR(angle) * vertical);
    }
  }
  return result;
}

CVector3f CBurstFireMP1::GetError() const { return GetError(GetMaxHorizontalError(), GetMaxVerticalError()); }

CVector3f CBurstFireMP1::GetDistanceCompensatedError(float distance, float maxErrorDistance) const {
  float horizontal = GetMaxHorizontalError();
  float vertical = GetMaxVerticalError();
  const float ratio = distance / maxErrorDistance;
  horizontal = rstl::min_val(horizontal, ratio * horizontal);
  vertical = rstl::min_val(vertical, ratio * vertical);
  return GetError(horizontal, vertical);
}

float CBurstFireMP1::GetMaxHorizontalError() const { return gpTweakPlayer->GetPlayerXYHalfExtent() * 3.625f + 0.2f; }

float CBurstFireMP1::GetMaxVerticalError() const { return gpTweakPlayer->GetEyeOffset(); }
