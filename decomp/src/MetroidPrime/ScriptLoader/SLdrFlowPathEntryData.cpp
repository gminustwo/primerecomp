// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlowPathEntryData.hpp"

SLdrFlowPathEntryData::SLdrFlowPathEntryData()
: x38_(false) {}

SLdrFlowPathEntryData::~SLdrFlowPathEntryData() {}

void SLdrFlowPathEntryData::Load(SLdrFlowPathEntryData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf7ee90a2:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x816b8686:
      to.x38_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlowPathEntryData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf7ee90a2:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlowPathEntryData::DeepCopyTo(const SLdrFlowPathEntryData& from, SLdrFlowPathEntryData& to) {
  to.mSpline = from.mSpline;
  to.x38_ = from.x38_;
}

SLdrFlowPathEntryData SLdrFlowPathEntryData::MakeCopy(const SLdrFlowPathEntryData& from) {
  SLdrFlowPathEntryData copy;
  DeepCopyTo(from, copy);
  return copy;
}
