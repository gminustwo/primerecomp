// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCommandImageMapping.hpp"

SLdrCommandImageMapping::SLdrCommandImageMapping()
: x0_(CDataEnumValue::Invalid())
, x4_(CObjectId::Invalid()) {}

SLdrCommandImageMapping::~SLdrCommandImageMapping() {}

void SLdrCommandImageMapping::Load(SLdrCommandImageMapping& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x78ee7f1d:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xeef1e063:
      to.x4_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCommandImageMapping::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCommandImageMapping::DeepCopyTo(const SLdrCommandImageMapping& from, SLdrCommandImageMapping& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrCommandImageMapping SLdrCommandImageMapping::MakeCopy(const SLdrCommandImageMapping& from) {
  SLdrCommandImageMapping copy;
  DeepCopyTo(from, copy);
  return copy;
}
