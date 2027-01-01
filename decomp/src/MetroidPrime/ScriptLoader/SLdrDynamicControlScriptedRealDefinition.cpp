// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlScriptedRealDefinition.hpp"

SLdrDynamicControlScriptedRealDefinition::SLdrDynamicControlScriptedRealDefinition()
: x8_(CDataEnumValue::Invalid())
, xc_(0.0f) {}

SLdrDynamicControlScriptedRealDefinition::~SLdrDynamicControlScriptedRealDefinition() {}

void SLdrDynamicControlScriptedRealDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDynamicControlScriptedRealDefinition::Load(SLdrDynamicControlScriptedRealDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf50ecfa4:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xbf86350a:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlScriptedRealDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicControlScriptedRealDefinition::DeepCopyTo(const SLdrDynamicControlScriptedRealDefinition& from, SLdrDynamicControlScriptedRealDefinition& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrDynamicControlScriptedRealDefinition SLdrDynamicControlScriptedRealDefinition::MakeCopy(const SLdrDynamicControlScriptedRealDefinition& from) {
  SLdrDynamicControlScriptedRealDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDynamicControlScriptedRealDefinition);
