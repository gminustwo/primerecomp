// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyAttacked.hpp"

SLdrCreatureConditionRecentlyAttacked::SLdrCreatureConditionRecentlyAttacked()
: mMaxTime(0.1f) {}

SLdrCreatureConditionRecentlyAttacked::~SLdrCreatureConditionRecentlyAttacked() {}

ETypedefInterfaceType SLdrCreatureConditionRecentlyAttacked::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xec382ee2); }

void SLdrCreatureConditionRecentlyAttacked::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionRecentlyAttacked::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionRecentlyAttacked > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionRecentlyAttacked >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionRecentlyAttacked::Load(SLdrCreatureConditionRecentlyAttacked& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc7afc108:
      to.mMaxTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionRecentlyAttacked::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionRecentlyAttacked::DeepCopyTo(const SLdrCreatureConditionRecentlyAttacked& from, SLdrCreatureConditionRecentlyAttacked& to) {
  to.mMaxTime = from.mMaxTime;
}

SLdrCreatureConditionRecentlyAttacked SLdrCreatureConditionRecentlyAttacked::MakeCopy(const SLdrCreatureConditionRecentlyAttacked& from) {
  SLdrCreatureConditionRecentlyAttacked copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionRecentlyAttacked);
