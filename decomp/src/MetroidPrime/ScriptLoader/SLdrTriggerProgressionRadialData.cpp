// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerProgressionRadialData.hpp"

SLdrTriggerProgressionRadialData::SLdrTriggerProgressionRadialData()
: x0_(0) {}

SLdrTriggerProgressionRadialData::~SLdrTriggerProgressionRadialData() {}

void SLdrTriggerProgressionRadialData::Load(SLdrTriggerProgressionRadialData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc8f47cd0:
      to.x0_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerProgressionRadialData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTriggerProgressionRadialData::DeepCopyTo(const SLdrTriggerProgressionRadialData& from, SLdrTriggerProgressionRadialData& to) {
  to.x0_ = from.x0_;
}

SLdrTriggerProgressionRadialData SLdrTriggerProgressionRadialData::MakeCopy(const SLdrTriggerProgressionRadialData& from) {
  SLdrTriggerProgressionRadialData copy;
  DeepCopyTo(from, copy);
  return copy;
}
