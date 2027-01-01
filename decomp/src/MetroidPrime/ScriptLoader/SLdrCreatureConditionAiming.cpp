// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionAiming.hpp"

SLdrCreatureConditionAiming::SLdrCreatureConditionAiming()
: mMinTime(0.001f) {}

SLdrCreatureConditionAiming::~SLdrCreatureConditionAiming() {}

ETypedefInterfaceType SLdrCreatureConditionAiming::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6419129d); }

void SLdrCreatureConditionAiming::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionAiming::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionAiming > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionAiming >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionAiming::Load(SLdrCreatureConditionAiming& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x723b2863:
      to.mMinTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionAiming::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionAiming::DeepCopyTo(const SLdrCreatureConditionAiming& from, SLdrCreatureConditionAiming& to) {
  to.mMinTime = from.mMinTime;
}

SLdrCreatureConditionAiming SLdrCreatureConditionAiming::MakeCopy(const SLdrCreatureConditionAiming& from) {
  SLdrCreatureConditionAiming copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionAiming);
