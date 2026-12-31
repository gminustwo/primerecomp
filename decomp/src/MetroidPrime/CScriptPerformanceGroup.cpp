#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CPerformanceGroupManager.hpp"
#include "MetroidPrime/CPerformanceGroupManagerResourceData.hpp"

CScriptPerformanceGroupResourceData::CScriptPerformanceGroupResourceData(CInputStream& in)
: mId(CGuid::skInvalidGuidBase), mActive(true) {
  in.SkipAhead(in.ReadInt32()); // its name
  mId = CGuid(in);
  mActive = in.ReadUint8() != 0;
  const ushort count = in.ReadUint16();
  mLayers.reserve(count);
  for (uint i = 0; i < count; ++i) {
    mLayers.push_back(CGuid(in));
  }
}

CScriptPerformanceGroup::CScriptPerformanceGroup(const CScriptPerformanceGroupResourceData& data)
: mData(&data), mActive(data.mActive) {}

bool CScriptPerformanceGroup::IsActive() const { return mActive; }

void CScriptPerformanceGroup::SetActive(bool active) { mActive = active; }
