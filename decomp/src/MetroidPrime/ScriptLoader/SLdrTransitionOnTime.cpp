// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTransitionOnTime.hpp"

SLdrTransitionOnTime::SLdrTransitionOnTime()
: x0_(CDataEnumValue::Invalid())
, x4_(0) {}

SLdrTransitionOnTime::~SLdrTransitionOnTime() {}

void SLdrTransitionOnTime::Load(SLdrTransitionOnTime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe9e72421:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xbe78b78e:
      to.x4_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTransitionOnTime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTransitionOnTime::DeepCopyTo(const SLdrTransitionOnTime& from, SLdrTransitionOnTime& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrTransitionOnTime SLdrTransitionOnTime::MakeCopy(const SLdrTransitionOnTime& from) {
  SLdrTransitionOnTime copy;
  DeepCopyTo(from, copy);
  return copy;
}
