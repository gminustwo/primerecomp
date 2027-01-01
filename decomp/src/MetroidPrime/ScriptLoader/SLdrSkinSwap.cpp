// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSkinSwap.hpp"

SLdrSkinSwap::SLdrSkinSwap() {}

SLdrSkinSwap::~SLdrSkinSwap() {}

void SLdrSkinSwap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSkinSwap::Load(SLdrSkinSwap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x722be25b:
      NScriptLoader::LoadTexts(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSkinSwap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x722be25b:
      NScriptLoader::AddListSize< rstl::string >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSkinSwap::DeepCopyTo(const SLdrSkinSwap& from, SLdrSkinSwap& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrSkinSwap SLdrSkinSwap::MakeCopy(const SLdrSkinSwap& from) {
  SLdrSkinSwap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSkinSwap);
