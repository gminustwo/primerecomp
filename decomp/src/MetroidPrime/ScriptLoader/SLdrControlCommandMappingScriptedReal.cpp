// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingScriptedReal.hpp"

SLdrControlCommandMappingScriptedReal::SLdrControlCommandMappingScriptedReal()
: x8_(CDataEnumValue::Invalid()) {}

SLdrControlCommandMappingScriptedReal::~SLdrControlCommandMappingScriptedReal() {}

void SLdrControlCommandMappingScriptedReal::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingScriptedReal::Load(SLdrControlCommandMappingScriptedReal& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x20806651:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingScriptedReal::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingScriptedReal::DeepCopyTo(const SLdrControlCommandMappingScriptedReal& from, SLdrControlCommandMappingScriptedReal& to) {
  to.x8_ = from.x8_;
}

SLdrControlCommandMappingScriptedReal SLdrControlCommandMappingScriptedReal::MakeCopy(const SLdrControlCommandMappingScriptedReal& from) {
  SLdrControlCommandMappingScriptedReal copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingScriptedReal);
