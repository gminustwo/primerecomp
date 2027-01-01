// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatStateProxy.hpp"

SLdrCombatStateProxy::SLdrCombatStateProxy() {}

SLdrCombatStateProxy::~SLdrCombatStateProxy() {}

void SLdrCombatStateProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCombatStateProxy::Load(SLdrCombatStateProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1dac4bbe:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatStateProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1dac4bbe:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICombatStateCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCombatStateProxy::DeepCopyTo(const SLdrCombatStateProxy& from, SLdrCombatStateProxy& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrCombatStateProxy SLdrCombatStateProxy::MakeCopy(const SLdrCombatStateProxy& from) {
  SLdrCombatStateProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCombatStateProxy);
