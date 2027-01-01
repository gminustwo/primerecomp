// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseToEvents.hpp"

SLdrPhaseToEvents::SLdrPhaseToEvents() {}

SLdrPhaseToEvents::~SLdrPhaseToEvents() {}

void SLdrPhaseToEvents::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhaseToEvents::Load(SLdrPhaseToEvents& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2ff4fe0d:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x37204603:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseToEvents::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2ff4fe0d:
      NScriptLoader::AddValuesSize< float >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0x37204603:
      NScriptLoader::AddListSize< SLdrPhaseEvent >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhaseToEvents::DeepCopyTo(const SLdrPhaseToEvents& from, SLdrPhaseToEvents& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
}

SLdrPhaseToEvents SLdrPhaseToEvents::MakeCopy(const SLdrPhaseToEvents& from) {
  SLdrPhaseToEvents copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhaseToEvents);
