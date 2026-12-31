// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionModifiers.hpp"

SLdrTriggerDetectionModifiers::SLdrTriggerDetectionModifiers()
: x0_(false)
, x1_(false)
, x2_(false) {}

SLdrTriggerDetectionModifiers::~SLdrTriggerDetectionModifiers() {}

void SLdrTriggerDetectionModifiers::Load(SLdrTriggerDetectionModifiers& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0ff6d177:
      to.x0_ = in.ReadBool();
      break;
    case 0x38f63e1c:
      to.x1_ = in.ReadBool();
      break;
    case 0xc4866ada:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerDetectionModifiers::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTriggerDetectionModifiers::DeepCopyTo(const SLdrTriggerDetectionModifiers& from, SLdrTriggerDetectionModifiers& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrTriggerDetectionModifiers SLdrTriggerDetectionModifiers::MakeCopy(const SLdrTriggerDetectionModifiers& from) {
  SLdrTriggerDetectionModifiers copy;
  DeepCopyTo(from, copy);
  return copy;
}
