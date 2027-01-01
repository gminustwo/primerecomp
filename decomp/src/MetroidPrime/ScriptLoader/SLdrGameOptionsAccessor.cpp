// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionsAccessor.hpp"

SLdrGameOptionsAccessor::SLdrGameOptionsAccessor()
: x8_(CDataEnumValue::Invalid()) {}

SLdrGameOptionsAccessor::~SLdrGameOptionsAccessor() {}

void SLdrGameOptionsAccessor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGameOptionsAccessor::Load(SLdrGameOptionsAccessor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7c675c79:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionsAccessor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionsAccessor::DeepCopyTo(const SLdrGameOptionsAccessor& from, SLdrGameOptionsAccessor& to) {
  to.x8_ = from.x8_;
}

SLdrGameOptionsAccessor SLdrGameOptionsAccessor::MakeCopy(const SLdrGameOptionsAccessor& from) {
  SLdrGameOptionsAccessor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGameOptionsAccessor);
