// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuBoolean.hpp"

SLdrControlCommandMappingDebugMenuBoolean::SLdrControlCommandMappingDebugMenuBoolean()
: x8_(rstl::string_l("Controller/Control Scheme/Example/Entry"))
, x20_(false) {}

SLdrControlCommandMappingDebugMenuBoolean::~SLdrControlCommandMappingDebugMenuBoolean() {}

void SLdrControlCommandMappingDebugMenuBoolean::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingDebugMenuBoolean::Load(SLdrControlCommandMappingDebugMenuBoolean& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdae3aa42:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x202b4e51:
      to.x20_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingDebugMenuBoolean::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingDebugMenuBoolean::DeepCopyTo(const SLdrControlCommandMappingDebugMenuBoolean& from, SLdrControlCommandMappingDebugMenuBoolean& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
}

SLdrControlCommandMappingDebugMenuBoolean SLdrControlCommandMappingDebugMenuBoolean::MakeCopy(const SLdrControlCommandMappingDebugMenuBoolean& from) {
  SLdrControlCommandMappingDebugMenuBoolean copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingDebugMenuBoolean);
