// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionLineOfSight.hpp"

SLdrScriptConditionLineOfSight::SLdrScriptConditionLineOfSight()
: mMinTime(0.001f) {}

SLdrScriptConditionLineOfSight::~SLdrScriptConditionLineOfSight() {}

ETypedefInterfaceType SLdrScriptConditionLineOfSight::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe6c4cfea); }

void SLdrScriptConditionLineOfSight::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionLineOfSight::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionLineOfSight > copy = rstl::make_ncrc_ptr< SLdrScriptConditionLineOfSight >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionLineOfSight::Load(SLdrScriptConditionLineOfSight& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x695b7b66:
      to.mMinTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionLineOfSight::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptConditionLineOfSight::DeepCopyTo(const SLdrScriptConditionLineOfSight& from, SLdrScriptConditionLineOfSight& to) {
  to.mMinTime = from.mMinTime;
}

SLdrScriptConditionLineOfSight SLdrScriptConditionLineOfSight::MakeCopy(const SLdrScriptConditionLineOfSight& from) {
  SLdrScriptConditionLineOfSight copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionLineOfSight);
