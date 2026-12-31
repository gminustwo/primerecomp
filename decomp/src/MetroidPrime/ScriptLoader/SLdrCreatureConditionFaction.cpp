// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionFaction.hpp"

SLdrCreatureConditionFaction::SLdrCreatureConditionFaction() {}

SLdrCreatureConditionFaction::~SLdrCreatureConditionFaction() {}

ETypedefInterfaceType SLdrCreatureConditionFaction::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9e6048f5); }

void SLdrCreatureConditionFaction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionFaction::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionFaction > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionFaction >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionFaction::Load(SLdrCreatureConditionFaction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e3005e9:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionFaction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e3005e9:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionFaction::DeepCopyTo(const SLdrCreatureConditionFaction& from, SLdrCreatureConditionFaction& to) {
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
}

SLdrCreatureConditionFaction SLdrCreatureConditionFaction::MakeCopy(const SLdrCreatureConditionFaction& from) {
  SLdrCreatureConditionFaction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionFaction);
