// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerMiscOptions.hpp"

SLdrTriggerMiscOptions::SLdrTriggerMiscOptions()
: x0_(false)
, x1_(false)
, x2_(false) {}

SLdrTriggerMiscOptions::~SLdrTriggerMiscOptions() {}

void SLdrTriggerMiscOptions::Load(SLdrTriggerMiscOptions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbd8a224f:
      to.x0_ = in.ReadBool();
      break;
    case 0x07e569b6:
      to.x1_ = in.ReadBool();
      break;
    case 0x3639f1a1:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerMiscOptions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTriggerMiscOptions::DeepCopyTo(const SLdrTriggerMiscOptions& from, SLdrTriggerMiscOptions& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrTriggerMiscOptions SLdrTriggerMiscOptions::MakeCopy(const SLdrTriggerMiscOptions& from) {
  SLdrTriggerMiscOptions copy;
  DeepCopyTo(from, copy);
  return copy;
}
