// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFSMHotSwapper.hpp"

SLdrFSMHotSwapper::SLdrFSMHotSwapper() {}

SLdrFSMHotSwapper::~SLdrFSMHotSwapper() {}

void SLdrFSMHotSwapper::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFSMHotSwapper::Load(SLdrFSMHotSwapper& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3fade675:
      NScriptLoader::LoadStructures(to.mHotSwaps, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFSMHotSwapper::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3fade675:
      NScriptLoader::AddListSize< SLdrHotSwapFSM >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFSMHotSwapper::DeepCopyTo(const SLdrFSMHotSwapper& from, SLdrFSMHotSwapper& to) {
  NScriptLoader::DeepCopy(from.mHotSwaps, to.mHotSwaps);
}

SLdrFSMHotSwapper SLdrFSMHotSwapper::MakeCopy(const SLdrFSMHotSwapper& from) {
  SLdrFSMHotSwapper copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFSMHotSwapper);
