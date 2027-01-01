// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnumToRealMapping.hpp"

SLdrEnumToRealMapping::SLdrEnumToRealMapping()
: x0_(CDataEnumValue::Invalid())
, x4_(0.0f) {}

SLdrEnumToRealMapping::~SLdrEnumToRealMapping() {}

void SLdrEnumToRealMapping::Load(SLdrEnumToRealMapping& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x262d52f9:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xc37577dc:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnumToRealMapping::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnumToRealMapping::DeepCopyTo(const SLdrEnumToRealMapping& from, SLdrEnumToRealMapping& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrEnumToRealMapping SLdrEnumToRealMapping::MakeCopy(const SLdrEnumToRealMapping& from) {
  SLdrEnumToRealMapping copy;
  DeepCopyTo(from, copy);
  return copy;
}
