// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionMovementObstructed.hpp"

SLdrCreatureConditionMovementObstructed::SLdrCreatureConditionMovementObstructed() {}

SLdrCreatureConditionMovementObstructed::~SLdrCreatureConditionMovementObstructed() {}

ETypedefInterfaceType SLdrCreatureConditionMovementObstructed::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x626ce52b); }

void SLdrCreatureConditionMovementObstructed::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionMovementObstructed::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionMovementObstructed > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionMovementObstructed >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionMovementObstructed::Load(SLdrCreatureConditionMovementObstructed& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureConditionMovementObstructed::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionMovementObstructed::DeepCopyTo(const SLdrCreatureConditionMovementObstructed& from, SLdrCreatureConditionMovementObstructed& to) {
}

SLdrCreatureConditionMovementObstructed SLdrCreatureConditionMovementObstructed::MakeCopy(const SLdrCreatureConditionMovementObstructed& from) {
  SLdrCreatureConditionMovementObstructed copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionMovementObstructed);
