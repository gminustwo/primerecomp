// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBakedLightingPriorityModifierMP1.hpp"

SLdrBakedLightingPriorityModifierMP1::SLdrBakedLightingPriorityModifierMP1()
: x8_(1) {}

SLdrBakedLightingPriorityModifierMP1::~SLdrBakedLightingPriorityModifierMP1() {}

void SLdrBakedLightingPriorityModifierMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBakedLightingPriorityModifierMP1::Load(SLdrBakedLightingPriorityModifierMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8582d268:
      to.x8_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBakedLightingPriorityModifierMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBakedLightingPriorityModifierMP1::DeepCopyTo(const SLdrBakedLightingPriorityModifierMP1& from, SLdrBakedLightingPriorityModifierMP1& to) {
  to.x8_ = from.x8_;
}

SLdrBakedLightingPriorityModifierMP1 SLdrBakedLightingPriorityModifierMP1::MakeCopy(const SLdrBakedLightingPriorityModifierMP1& from) {
  SLdrBakedLightingPriorityModifierMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBakedLightingPriorityModifierMP1);
