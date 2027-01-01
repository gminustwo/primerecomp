#include "Kyoto/Audio/CAudioBus.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

CAudioBus::CAudioBus(CInputStream& in)
: mId(in.ReadUint8()), mParentId(in.ReadUint8()), mIsolated(in.ReadBool()), mParent(nullptr), mData(in) {
  in.SkipAhead(in.ReadInt32()); // its name
}

CAudioBusData CAudioBus::BuildHierarchicalData() const {
  CAudioBusData data(mData);
  for (const CAudioBus* bus = mParent; bus != nullptr; bus = bus->mParent) {
    data.MergeValues(bus->mData);
    data.mFilter.CombineFilter(bus->mData.mFilter);
  }
  return data;
}
