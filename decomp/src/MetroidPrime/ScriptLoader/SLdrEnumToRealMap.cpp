// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnumToRealMap.hpp"

SLdrEnumToRealMap::SLdrEnumToRealMap()
: x30_(0.0f) {}

SLdrEnumToRealMap::~SLdrEnumToRealMap() {}

void SLdrEnumToRealMap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnumToRealMap::Load(SLdrEnumToRealMap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xedd419f7:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x18ba4e8a:
      to.x30_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnumToRealMap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xedd419f7:
      NScriptLoader::AddListSize< SLdrEnumToRealMapping >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEnumToRealMap::DeepCopyTo(const SLdrEnumToRealMap& from, SLdrEnumToRealMap& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrEnumToRealMap SLdrEnumToRealMap::MakeCopy(const SLdrEnumToRealMap& from) {
  SLdrEnumToRealMap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnumToRealMap);
