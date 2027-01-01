// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTerrainClutterSet.hpp"

SLdrTerrainClutterSet::SLdrTerrainClutterSet() {}

SLdrTerrainClutterSet::~SLdrTerrainClutterSet() {}

void SLdrTerrainClutterSet::Load(SLdrTerrainClutterSet& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x104b019e:
      NScriptLoader::LoadStructures(to.x0_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTerrainClutterSet::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x104b019e:
      NScriptLoader::AddListSize< SLdrTerrainClutterDescription >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTerrainClutterSet::DeepCopyTo(const SLdrTerrainClutterSet& from, SLdrTerrainClutterSet& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
}

SLdrTerrainClutterSet SLdrTerrainClutterSet::MakeCopy(const SLdrTerrainClutterSet& from) {
  SLdrTerrainClutterSet copy;
  DeepCopyTo(from, copy);
  return copy;
}
