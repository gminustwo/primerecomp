// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimVisibilityStateDataGroup.hpp"

SLdrAnimVisibilityStateDataGroup::SLdrAnimVisibilityStateDataGroup() {}

SLdrAnimVisibilityStateDataGroup::~SLdrAnimVisibilityStateDataGroup() {}

void SLdrAnimVisibilityStateDataGroup::Load(SLdrAnimVisibilityStateDataGroup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb784d31e:
      NScriptLoader::LoadStructures(to.x0_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimVisibilityStateDataGroup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb784d31e:
      NScriptLoader::AddListSize< SLdrAnimVisibilityStateData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimVisibilityStateDataGroup::DeepCopyTo(const SLdrAnimVisibilityStateDataGroup& from, SLdrAnimVisibilityStateDataGroup& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
}

SLdrAnimVisibilityStateDataGroup SLdrAnimVisibilityStateDataGroup::MakeCopy(const SLdrAnimVisibilityStateDataGroup& from) {
  SLdrAnimVisibilityStateDataGroup copy;
  DeepCopyTo(from, copy);
  return copy;
}
