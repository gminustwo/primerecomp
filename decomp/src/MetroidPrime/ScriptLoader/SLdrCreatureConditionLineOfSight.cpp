// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionLineOfSight.hpp"

SLdrCreatureConditionLineOfSight::SLdrCreatureConditionLineOfSight()
: mMinTime(0.001f) {}

SLdrCreatureConditionLineOfSight::~SLdrCreatureConditionLineOfSight() {}

ETypedefInterfaceType SLdrCreatureConditionLineOfSight::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0f1b44da); }

void SLdrCreatureConditionLineOfSight::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionLineOfSight::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionLineOfSight > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionLineOfSight >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionLineOfSight::Load(SLdrCreatureConditionLineOfSight& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x226e9800:
      to.mMinTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionLineOfSight::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionLineOfSight::DeepCopyTo(const SLdrCreatureConditionLineOfSight& from, SLdrCreatureConditionLineOfSight& to) {
  to.mMinTime = from.mMinTime;
}

SLdrCreatureConditionLineOfSight SLdrCreatureConditionLineOfSight::MakeCopy(const SLdrCreatureConditionLineOfSight& from) {
  SLdrCreatureConditionLineOfSight copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionLineOfSight);
