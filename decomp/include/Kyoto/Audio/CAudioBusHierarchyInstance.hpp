#pragma once

#include "Kyoto/Audio/CAudioBusHierarchy.hpp"
#include "Kyoto/Audio/CAudioBusInstance.hpp"
#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"
#include "Kyoto/Audio/CAxalAudioBusOverrides.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/array.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAxalSystem;
template < typename T >
class TLockedToken;

// The busses as they are played now, with the commands and overrides that work on them.
class CAudioBusHierarchyInstance {
public:
  CAudioBusHierarchyInstance();

  void RegisterAudioBusHierarchy(const TLockedToken< CAudioBusHierarchy >& hierarchy);
  void UnregisterAudioBusHierarchy();
  // Whether something made for that hierarchy fits this one. None at all fits every one.
  bool CheckResourceId(const CObjectId& id) const;
  NAxal::TAudioBusses Update(float dt, CAxalSystem& system); // those that got louder or quieter
  void CacheCommandsForBus(uchar bus);
  void ClearChangedAudioBusses();
  NAxal::TAudioBusses GetAllValidBusIds() const;
  void ResetCachedStatusForAudioBusCommands();
  void ApplySoloToBuses(const rstl::bitset< 255 >& busses, float time);
  void UnapplySoloToBuses(const rstl::bitset< 255 >& busses, float time);
  NAxal::TAudioBusses GetAllAffectedBusses(const NAxal::SAudioBusCommand& command) const;

  // Null when there is none. The names of these are guesses.
  inline CAudioBusInstance* GetBus(uchar id) {
    if (mBusses.empty() || mIndices[id] == mInvalidIndex) {
      return nullptr;
    }
    return mBusses.data() + mIndices[id];
  }
  inline const CAudioBusInstance* GetBus(uchar id) const {
    return const_cast< CAudioBusHierarchyInstance* >(this)->GetBus(id);
  }
  inline int GetBusCount() const { return mBusses.size(); }
  inline const CObjectId& GetResourceId() const { return mResourceId; }
  inline const CAudioBusHierarchy& GetHierarchy() const { return mHierarchy; }
  inline CAxalAudioBusCommands& Commands() { return mCommands; }
  inline CAxalAudioBusOverrides& Overrides() { return mOverrides; }

private:
  void BuildAudioBusHierarchy();

  uchar mInvalidIndex; // 255
  rstl::vector< CAudioBusInstance > mBusses;
  rstl::array< uchar, 256 > mIndices; // into them, by id
  NAxal::TAudioBusses mOtherBusses; // those that commands for all others may reach; the name is a guess
  CObjectId mResourceId;
  CAudioBusHierarchy mHierarchy;
  CAxalAudioBusCommands mCommands;
  CAxalAudioBusOverrides mOverrides;
};
CHECK_SIZEOF(CAudioBusHierarchyInstance, 0x14f0);
