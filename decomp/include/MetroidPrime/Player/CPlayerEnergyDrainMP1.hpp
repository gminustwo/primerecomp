#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;

class CEnergyDrainSourceMP1 {
public:
  inline CEnergyDrainSourceMP1(TUniqueId id, float intensity) : mSourceId(id), mIntensity(intensity) {}

  inline TUniqueId GetEnergyDrainSourceId() const { return mSourceId; }
  inline float GetEnergyDrainIntensity() const { return mIntensity; }
  inline void SetEnergyDrainIntensity(float intensity) { mIntensity = intensity; }
  inline bool operator<(const CEnergyDrainSourceMP1& other) const {
    return mSourceId.GetRaw() < other.mSourceId.GetRaw();
  }

private:
  TUniqueId mSourceId;
  float mIntensity;
};
CHECK_SIZEOF(CEnergyDrainSourceMP1, 8);

// The Metroids that hold on to the player.
class CPlayerEnergyDrainMP1 {
public:
  explicit CPlayerEnergyDrainMP1(uint numSources);

  bool AddEnergyDrainSource(TUniqueId id, float intensity);
  void RemoveEnergyDrainSource(TUniqueId id);
  float GetEnergyDrainIntensity() const;
  void ProcessEnergyDrain(const CStateManager& mgr, float dt);

  inline const rstl::vector< CEnergyDrainSourceMP1 >& GetEnergyDrainSources() const { return mSources; }
  inline float GetEnergyDrainTime() const { return mEnergyDrainTime; }

private:
  rstl::vector< CEnergyDrainSourceMP1 > mSources;
  float mEnergyDrainTime;
};
CHECK_SIZEOF(CPlayerEnergyDrainMP1, 0x18);
