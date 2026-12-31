// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChordIntervalEntry.hpp"

SLdrChordIntervalEntry::SLdrChordIntervalEntry()
: x0_(0)
, x4_(1.0f) {}

SLdrChordIntervalEntry::~SLdrChordIntervalEntry() {}

void SLdrChordIntervalEntry::Load(SLdrChordIntervalEntry& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf48ad68f:
      to.x0_ = in.ReadUint32();
      break;
    case 0x11b6b1af:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChordIntervalEntry::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrChordIntervalEntry::DeepCopyTo(const SLdrChordIntervalEntry& from, SLdrChordIntervalEntry& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrChordIntervalEntry SLdrChordIntervalEntry::MakeCopy(const SLdrChordIntervalEntry& from) {
  SLdrChordIntervalEntry copy;
  DeepCopyTo(from, copy);
  return copy;
}
