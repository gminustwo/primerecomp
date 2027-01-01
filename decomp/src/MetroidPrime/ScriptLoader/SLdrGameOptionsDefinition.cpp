// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionsDefinition.hpp"

SLdrGameOptionsDefinition::SLdrGameOptionsDefinition() {}

SLdrGameOptionsDefinition::~SLdrGameOptionsDefinition() {}

void SLdrGameOptionsDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGameOptionsDefinition::Load(SLdrGameOptionsDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc28a7ecd:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionsDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc28a7ecd:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIGameOption > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGameOptionsDefinition::DeepCopyTo(const SLdrGameOptionsDefinition& from, SLdrGameOptionsDefinition& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrGameOptionsDefinition SLdrGameOptionsDefinition::MakeCopy(const SLdrGameOptionsDefinition& from) {
  SLdrGameOptionsDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGameOptionsDefinition);
