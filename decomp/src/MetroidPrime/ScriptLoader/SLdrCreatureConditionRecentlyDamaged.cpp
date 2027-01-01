// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyDamaged.hpp"

SLdrCreatureConditionRecentlyDamaged::SLdrCreatureConditionRecentlyDamaged()
: mMaxTime(0.0f) {}

SLdrCreatureConditionRecentlyDamaged::~SLdrCreatureConditionRecentlyDamaged() {}

ETypedefInterfaceType SLdrCreatureConditionRecentlyDamaged::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x68c63618); }

void SLdrCreatureConditionRecentlyDamaged::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionRecentlyDamaged::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionRecentlyDamaged > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionRecentlyDamaged >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionRecentlyDamaged::Load(SLdrCreatureConditionRecentlyDamaged& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x720cbdab:
      to.mMaxTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionRecentlyDamaged::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionRecentlyDamaged::DeepCopyTo(const SLdrCreatureConditionRecentlyDamaged& from, SLdrCreatureConditionRecentlyDamaged& to) {
  to.mMaxTime = from.mMaxTime;
}

SLdrCreatureConditionRecentlyDamaged SLdrCreatureConditionRecentlyDamaged::MakeCopy(const SLdrCreatureConditionRecentlyDamaged& from) {
  SLdrCreatureConditionRecentlyDamaged copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionRecentlyDamaged);
