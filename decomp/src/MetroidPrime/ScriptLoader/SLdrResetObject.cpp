// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrResetObject.hpp"

SLdrResetObject::SLdrResetObject() {}

SLdrResetObject::~SLdrResetObject() {}

void SLdrResetObject::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrResetObject::Load(SLdrResetObject& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrResetObject::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrResetObject::DeepCopyTo(const SLdrResetObject& from, SLdrResetObject& to) {
}

SLdrResetObject SLdrResetObject::MakeCopy(const SLdrResetObject& from) {
  SLdrResetObject copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrResetObject);
