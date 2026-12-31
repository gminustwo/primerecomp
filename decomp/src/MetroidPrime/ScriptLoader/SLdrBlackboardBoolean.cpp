// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBlackboardBoolean.hpp"

SLdrBlackboardBoolean::SLdrBlackboardBoolean()
: x8_(CDataEnumValue::Invalid())
, xc_(false) {}

SLdrBlackboardBoolean::~SLdrBlackboardBoolean() {}

void SLdrBlackboardBoolean::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBlackboardBoolean::Load(SLdrBlackboardBoolean& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa9be1b4d:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x96c04c0c:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBlackboardBoolean::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBlackboardBoolean::DeepCopyTo(const SLdrBlackboardBoolean& from, SLdrBlackboardBoolean& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrBlackboardBoolean SLdrBlackboardBoolean::MakeCopy(const SLdrBlackboardBoolean& from) {
  SLdrBlackboardBoolean copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBlackboardBoolean);
