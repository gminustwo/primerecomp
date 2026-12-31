// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionGrabbedTarget.hpp"

SLdrCreatureConditionGrabbedTarget::SLdrCreatureConditionGrabbedTarget() {}

SLdrCreatureConditionGrabbedTarget::~SLdrCreatureConditionGrabbedTarget() {}

ETypedefInterfaceType SLdrCreatureConditionGrabbedTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8f9f7f7d); }

void SLdrCreatureConditionGrabbedTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionGrabbedTarget::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionGrabbedTarget > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionGrabbedTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionGrabbedTarget::Load(SLdrCreatureConditionGrabbedTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureConditionGrabbedTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionGrabbedTarget::DeepCopyTo(const SLdrCreatureConditionGrabbedTarget& from, SLdrCreatureConditionGrabbedTarget& to) {
}

SLdrCreatureConditionGrabbedTarget SLdrCreatureConditionGrabbedTarget::MakeCopy(const SLdrCreatureConditionGrabbedTarget& from) {
  SLdrCreatureConditionGrabbedTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionGrabbedTarget);
