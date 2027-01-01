// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyTurned.hpp"

SLdrCreatureConditionRecentlyTurned::SLdrCreatureConditionRecentlyTurned()
: mMaxTime(0.1f) {}

SLdrCreatureConditionRecentlyTurned::~SLdrCreatureConditionRecentlyTurned() {}

ETypedefInterfaceType SLdrCreatureConditionRecentlyTurned::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe6577b10); }

void SLdrCreatureConditionRecentlyTurned::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionRecentlyTurned::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionRecentlyTurned > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionRecentlyTurned >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionRecentlyTurned::Load(SLdrCreatureConditionRecentlyTurned& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc9469c0d:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0xe230d0fe:
      to.mMaxTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionRecentlyTurned::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc9469c0d:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionRecentlyTurned::DeepCopyTo(const SLdrCreatureConditionRecentlyTurned& from, SLdrCreatureConditionRecentlyTurned& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  to.mMaxTime = from.mMaxTime;
}

SLdrCreatureConditionRecentlyTurned SLdrCreatureConditionRecentlyTurned::MakeCopy(const SLdrCreatureConditionRecentlyTurned& from) {
  SLdrCreatureConditionRecentlyTurned copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionRecentlyTurned);
