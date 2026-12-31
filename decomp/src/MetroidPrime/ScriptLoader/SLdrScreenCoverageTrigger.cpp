// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScreenCoverageTrigger.hpp"

SLdrScreenCoverageTrigger::SLdrScreenCoverageTrigger()
: x8_(1e+02f)
, xc_(0.0f) {}

SLdrScreenCoverageTrigger::~SLdrScreenCoverageTrigger() {}

void SLdrScreenCoverageTrigger::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScreenCoverageTrigger::Load(SLdrScreenCoverageTrigger& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5a37c20e:
      to.x8_ = in.ReadReal32();
      break;
    case 0x80364c6e:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScreenCoverageTrigger::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScreenCoverageTrigger::DeepCopyTo(const SLdrScreenCoverageTrigger& from, SLdrScreenCoverageTrigger& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrScreenCoverageTrigger SLdrScreenCoverageTrigger::MakeCopy(const SLdrScreenCoverageTrigger& from) {
  SLdrScreenCoverageTrigger copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScreenCoverageTrigger);
