// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrToneSelectorScriptDriven.hpp"

SLdrToneSelectorScriptDriven::SLdrToneSelectorScriptDriven()
: x8_(8) {}

SLdrToneSelectorScriptDriven::~SLdrToneSelectorScriptDriven() {}

void SLdrToneSelectorScriptDriven::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrToneSelectorScriptDriven::Load(SLdrToneSelectorScriptDriven& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3709dc65:
      to.x8_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrToneSelectorScriptDriven::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrToneSelectorScriptDriven::DeepCopyTo(const SLdrToneSelectorScriptDriven& from, SLdrToneSelectorScriptDriven& to) {
  to.x8_ = from.x8_;
}

SLdrToneSelectorScriptDriven SLdrToneSelectorScriptDriven::MakeCopy(const SLdrToneSelectorScriptDriven& from) {
  SLdrToneSelectorScriptDriven copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrToneSelectorScriptDriven);
