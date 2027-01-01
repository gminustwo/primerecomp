#include "MetroidPrime/Player/CPlayerEnergyDrainMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "rstl/algorithm.hpp"

typedef rstl::less< CEnergyDrainSourceMP1 > TCompare;

CPlayerEnergyDrainMP1::CPlayerEnergyDrainMP1(uint numSources) : mEnergyDrainTime(0.f) {
  mSources.reserve(numSources);
}

bool CPlayerEnergyDrainMP1::AddEnergyDrainSource(TUniqueId id, float intensity) {
  const CEnergyDrainSourceMP1 source(id, intensity);
  const auto it = rstl::binary_find(mSources.begin(), mSources.end(), source, TCompare());
  if (it != mSources.end()) {
    (*it).SetEnergyDrainIntensity(intensity);
    return true;
  }
  if (mSources.size() < mSources.capacity()) {
    mSources.insert(rstl::lower_bound(mSources.begin(), mSources.end(), source, TCompare()), source);
    return true;
  }
  return false;
}

void CPlayerEnergyDrainMP1::RemoveEnergyDrainSource(TUniqueId id) {
  const CEnergyDrainSourceMP1 source(id, 0.f);
  const auto it = rstl::binary_find(mSources.begin(), mSources.end(), source, TCompare());
  if (it != mSources.end()) {
    mSources.erase(it);
  }
}

float CPlayerEnergyDrainMP1::GetEnergyDrainIntensity() const {
  float intensity = 0.f;
  for (const CEnergyDrainSourceMP1& source : mSources) {
    intensity += source.GetEnergyDrainIntensity();
  }
  return intensity;
}

void CPlayerEnergyDrainMP1::ProcessEnergyDrain(const CStateManager& mgr, float dt) {
  for (auto it = mSources.begin(); it != mSources.end(); ++it) {
    if (mgr.GetObjectManager().GetComponentById((*it).GetEnergyDrainSourceId()) == nullptr) {
      RemoveEnergyDrainSource((*it).GetEnergyDrainSourceId());
    }
  }
  mEnergyDrainTime = mSources.size() > 0 ? mEnergyDrainTime + dt : 0.f;
}
