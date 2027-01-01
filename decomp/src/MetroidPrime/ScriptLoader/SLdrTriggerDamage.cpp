// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerDamage.hpp"

SLdrTriggerDamage::SLdrTriggerDamage() {}

SLdrTriggerDamage::~SLdrTriggerDamage() {}

void SLdrTriggerDamage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTriggerDamage::Load(SLdrTriggerDamage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTriggerDamage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTriggerDamage::DeepCopyTo(const SLdrTriggerDamage& from, SLdrTriggerDamage& to) {
}

SLdrTriggerDamage SLdrTriggerDamage::MakeCopy(const SLdrTriggerDamage& from) {
  SLdrTriggerDamage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTriggerDamage);
