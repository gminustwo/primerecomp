#include "Kyoto/Audio/CAudioBusHierarchyInstance.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CMath.hpp"

CAudioBusHierarchyInstance::CAudioBusHierarchyInstance()
: mInvalidIndex(0xff), mResourceId(CObjectId::Invalid()) {
  __builtin_memset(&mIndices, mInvalidIndex, sizeof(mIndices));
}

void CAudioBusHierarchyInstance::RegisterAudioBusHierarchy(const TLockedToken< CAudioBusHierarchy >& hierarchy) {
  mResourceId = hierarchy.GetObjectTag().GetId();
  mHierarchy = **hierarchy;
  if ((*hierarchy)->GetBusses().empty()) {
    UnregisterAudioBusHierarchy();
  } else {
    BuildAudioBusHierarchy();
  }
}

void CAudioBusHierarchyInstance::UnregisterAudioBusHierarchy() {
  rstl::vector< CAudioBusInstance >().swap(mBusses);
  __builtin_memset(&mIndices, 0, sizeof(mIndices));
  mOtherBusses.clear();
  mResourceId = CObjectId::Invalid();
}

void CAudioBusHierarchyInstance::BuildAudioBusHierarchy() {
  const rstl::vector< CAudioBus >& busses = mHierarchy.GetBusses();
  mBusses.clear();
  mBusses.reserve(busses.size());
  __builtin_memset(&mIndices, mInvalidIndex, sizeof(mIndices));
  for (const CAudioBus& bus : busses) {
    mIndices[bus.GetId()] = mBusses.size();
    mBusses.emplace_back(bus);
  }
  for (const CAudioBus& bus : busses) {
    const uchar id = bus.GetId();
    for (const CAudioBus* above = &bus; above != nullptr && !above->IsIsolated();
         above = mHierarchy.GetBusById(above->GetParentId())) {
      mBusses[above - busses.data()].AddBus(id);
    }
  }
  NAxal::TAudioBusses isolated;
  for (int i = 0; i < busses.size(); ++i) {
    if (busses[i].IsIsolated()) {
      isolated |= mBusses[i].GetBusses();
    }
  }
  mOtherBusses = ~isolated;
}

bool CAudioBusHierarchyInstance::CheckResourceId(const CObjectId& id) const {
  return id == mResourceId || id == CObjectId::Invalid() || mResourceId == CObjectId::Invalid();
}

NAxal::TAudioBusses CAudioBusHierarchyInstance::Update(float dt, CAxalSystem& system) {
  mCommands.Update(dt, system);
  mOverrides.Update(dt);
  NAxal::TAudioBusses changed;
  for (CAudioBusInstance& bus : mBusses) {
    if (bus.Update(dt)) {
      changed.set(bus.GetId());
    }
  }
  mCommands.AddChangedBusses(changed);
  return changed;
}

void CAudioBusHierarchyInstance::CacheCommandsForBus(uchar bus) {
  if (bus == 0) {
    return;
  }
  CAudioBusInstance* instance = GetBus(bus);
  if (instance == nullptr) {
    return;
  }
  const bool commandChanged = mCommands.GetChangedBusses().test(bus);
  const bool overrideChanged = mOverrides.GetChangedBusses().test(bus);
  mCommands.ClearChangedBus(bus);
  mOverrides.ClearChangedBus(bus);
  if (!commandChanged && !overrideChanged && !mOverrides.HasAudioBusOverride(bus)) {
    return;
  }

  if (!instance->HasFlag(CAudioBusInstance::kF_Filters)) {
    CAudioBusInstance::TFilters filters;
    mCommands.MergeAudioBusFilters(bus, filters);
    NAxal::MergeFilterIntoBank(filters, mOverrides.GetOverriddenVoiceFilter(bus));
    NAxal::MergeFilterIntoBank(filters, mOverrides.GetOverriddenAuxFilter(bus));
    instance->SetCommandedFilters(filters);
  }
  if (!instance->HasFlag(CAudioBusInstance::kF_Pitch)) {
    const float ratio = mCommands.GetAudioBusPitchRatio(bus);
    instance->SetCommandedPitchRatio(ratio * mOverrides.GetOverriddenPitchRatio(bus));
  }
  if (!instance->HasFlag(CAudioBusInstance::kF_Volume)) {
    float volume;
    float clampedVolume;
    mCommands.GetAudioBusVolume(bus, volume, clampedVolume);
    const float overridden = mOverrides.GetOverriddenVolume_dB(bus);
    clampedVolume = mOverrides.GetOverriddenClampedVolume_dB(bus) + clampedVolume;
    const float sum = volume + CMath::FastMax(instance->GetData().mClampedVolume, clampedVolume);
    const float final = overridden + sum;
    instance->SetCommandedVolume(final, mCommands.GetAudioBusMute(bus));
  }
}

void CAudioBusHierarchyInstance::ClearChangedAudioBusses() {
  for (CAudioBusInstance& bus : mBusses) {
    if (bus.HasChanged()) {
      mCommands.ClearChangedBus(bus.GetId());
      mOverrides.ClearChangedBus(bus.GetId());
      bus.ClearChanged();
    }
  }
}

NAxal::TAudioBusses CAudioBusHierarchyInstance::GetAllValidBusIds() const {
  NAxal::TAudioBusses busses;
  for (const CAudioBusInstance& bus : mBusses) {
    busses.set(bus.GetId());
  }
  return busses;
}

void CAudioBusHierarchyInstance::ResetCachedStatusForAudioBusCommands() {
  for (CAudioBusInstance& bus : mBusses) {
    bus.ClearChanged();
  }
}

void CAudioBusHierarchyInstance::ApplySoloToBuses(const rstl::bitset< 255 >& busses, float time) {
  for (CAudioBusInstance& bus : mBusses) {
    if (busses.test(bus.GetId())) {
      bus.IncrementSoloCount(time);
    } else {
      bus.IncrementMuteCountDueToOtherSoloedBuses(time);
    }
  }
}

void CAudioBusHierarchyInstance::UnapplySoloToBuses(const rstl::bitset< 255 >& busses, float time) {
  for (CAudioBusInstance& bus : mBusses) {
    if (busses.test(bus.GetId())) {
      bus.DecrementSoloCount(time);
    } else {
      bus.DecrementMuteCountDueToOtherSoloedBuses(time);
    }
  }
}

NAxal::TAudioBusses
CAudioBusHierarchyInstance::GetAllAffectedBusses(const NAxal::SAudioBusCommand& command) const {
  NAxal::TAudioBusses busses;
  if (command.mWithBussesBelow) {
    for (int i = 1; i < NAxal::TAudioBusses::size(); ++i) {
      if (command.mBusses.test(i)) {
        if (const CAudioBusInstance* bus = GetBus(i)) {
          busses |= bus->GetBusses();
        }
      }
    }
  } else {
    busses = command.mBusses;
  }
  if (command.mAllOthers) {
    busses = ~busses;
    busses &= mOtherBusses;
  }
  return busses;
}
