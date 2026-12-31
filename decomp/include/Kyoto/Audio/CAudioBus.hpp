#pragma once

#include "Kyoto/Audio/CAudioBusData.hpp"
#include "types.h"

class CInputStream;

// A group of sounds that are set together, itself part of another.
class CAudioBus {
public:
  CAudioBus(CInputStream& in);

  // With all that the busses above it do.
  CAudioBusData BuildHierarchicalData() const;

  // The names of these are guesses.
  inline uchar GetId() const { return mId; }
  inline uchar GetParentId() const { return mParentId; }
  inline bool IsIsolated() const { return mIsolated; }
  inline void SetParent(const CAudioBus* parent) { mParent = parent; }

private:
  uchar mId;
  uchar mParentId; // 0 for none
  bool mIsolated; // what is done to the busses above it and theirs leaves it out; the name is a guess
  const CAudioBus* mParent;
  CAudioBusData mData;
};
CHECK_SIZEOF(CAudioBus, 0x40);
