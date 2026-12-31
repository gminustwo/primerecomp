// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuInt.hpp"

SLdrControlCommandMappingDebugMenuInt::SLdrControlCommandMappingDebugMenuInt()
: x8_(rstl::string_l("Controller/Control Scheme/Example/Entry"))
, x20_(0) {}

SLdrControlCommandMappingDebugMenuInt::~SLdrControlCommandMappingDebugMenuInt() {}

void SLdrControlCommandMappingDebugMenuInt::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingDebugMenuInt::Load(SLdrControlCommandMappingDebugMenuInt& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x64c47f3a:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x877cc112:
      to.x20_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingDebugMenuInt::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingDebugMenuInt::DeepCopyTo(const SLdrControlCommandMappingDebugMenuInt& from, SLdrControlCommandMappingDebugMenuInt& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
}

SLdrControlCommandMappingDebugMenuInt SLdrControlCommandMappingDebugMenuInt::MakeCopy(const SLdrControlCommandMappingDebugMenuInt& from) {
  SLdrControlCommandMappingDebugMenuInt copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingDebugMenuInt);
