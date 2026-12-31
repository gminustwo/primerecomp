// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChoreographer.hpp"

SLdrChoreographer::SLdrChoreographer() {}

SLdrChoreographer::~SLdrChoreographer() {}

void SLdrChoreographer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrChoreographer::Load(SLdrChoreographer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x03991a1b:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChoreographer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x03991a1b:
      NScriptLoader::AddListSize< SLdrChoreographySequence >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrChoreographer::DeepCopyTo(const SLdrChoreographer& from, SLdrChoreographer& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrChoreographer SLdrChoreographer::MakeCopy(const SLdrChoreographer& from) {
  SLdrChoreographer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrChoreographer);
