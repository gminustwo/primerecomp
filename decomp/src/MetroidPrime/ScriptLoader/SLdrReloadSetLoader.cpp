// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrReloadSetLoader.hpp"

SLdrReloadSetLoader::SLdrReloadSetLoader() {}

SLdrReloadSetLoader::~SLdrReloadSetLoader() {}

void SLdrReloadSetLoader::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrReloadSetLoader::Load(SLdrReloadSetLoader& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1bc676d9:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrReloadSetLoader::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1bc676d9:
      NScriptLoader::AddValuesSize< CGuid >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrReloadSetLoader::DeepCopyTo(const SLdrReloadSetLoader& from, SLdrReloadSetLoader& to) {
  to.x8_ = from.x8_;
}

SLdrReloadSetLoader SLdrReloadSetLoader::MakeCopy(const SLdrReloadSetLoader& from) {
  SLdrReloadSetLoader copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrReloadSetLoader);
