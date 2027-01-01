// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitives.hpp"

SLdrCharacterPrimitives::SLdrCharacterPrimitives() {}

SLdrCharacterPrimitives::~SLdrCharacterPrimitives() {}

void SLdrCharacterPrimitives::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCharacterPrimitives::Load(SLdrCharacterPrimitives& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5e3fc4de:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCharacterPrimitives::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5e3fc4de:
      NScriptLoader::AddListSize< SLdrCharacterPrimitive >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCharacterPrimitives::DeepCopyTo(const SLdrCharacterPrimitives& from, SLdrCharacterPrimitives& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrCharacterPrimitives SLdrCharacterPrimitives::MakeCopy(const SLdrCharacterPrimitives& from) {
  SLdrCharacterPrimitives copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCharacterPrimitives);
