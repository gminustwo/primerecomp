// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFootprint.hpp"

SLdrFootprint::SLdrFootprint()
: x30_(CVector3f(0.0f, 0.0f, 0.0f)) {}

SLdrFootprint::~SLdrFootprint() {}

void SLdrFootprint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFootprint::Load(SLdrFootprint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdd66cde2:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0xb702e6b3:
      to.x30_ = CVector3f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFootprint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdd66cde2:
      NScriptLoader::AddListSize< SLdrFootprintData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFootprint::DeepCopyTo(const SLdrFootprint& from, SLdrFootprint& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrFootprint SLdrFootprint::MakeCopy(const SLdrFootprint& from) {
  SLdrFootprint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFootprint);
