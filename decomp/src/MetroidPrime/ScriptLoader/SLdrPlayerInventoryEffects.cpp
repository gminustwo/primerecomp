// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerInventoryEffects.hpp"

SLdrPlayerInventoryEffects::SLdrPlayerInventoryEffects() {}

SLdrPlayerInventoryEffects::~SLdrPlayerInventoryEffects() {}

void SLdrPlayerInventoryEffects::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerInventoryEffects::Load(SLdrPlayerInventoryEffects& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0f7b4559:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerInventoryEffects::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0f7b4559:
      NScriptLoader::AddListSize< SLdrPlayerInventoryEffect >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerInventoryEffects::DeepCopyTo(const SLdrPlayerInventoryEffects& from, SLdrPlayerInventoryEffects& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrPlayerInventoryEffects SLdrPlayerInventoryEffects::MakeCopy(const SLdrPlayerInventoryEffects& from) {
  SLdrPlayerInventoryEffects copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerInventoryEffects);
