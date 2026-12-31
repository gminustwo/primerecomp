// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInventoryInitializer.hpp"

SLdrInventoryInitializer::SLdrInventoryInitializer() {}

SLdrInventoryInitializer::~SLdrInventoryInitializer() {}

void SLdrInventoryInitializer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrInventoryInitializer::Load(SLdrInventoryInitializer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x628b57ac:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInventoryInitializer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x628b57ac:
      NScriptLoader::AddListSize< SLdrInventoryItemSettings >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrInventoryInitializer::DeepCopyTo(const SLdrInventoryInitializer& from, SLdrInventoryInitializer& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrInventoryInitializer SLdrInventoryInitializer::MakeCopy(const SLdrInventoryInitializer& from) {
  SLdrInventoryInitializer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrInventoryInitializer);
