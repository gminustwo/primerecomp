// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAttackManagerTimeSinceLastAction.hpp"

SLdrAttackManagerTimeSinceLastAction::SLdrAttackManagerTimeSinceLastAction() {}

SLdrAttackManagerTimeSinceLastAction::~SLdrAttackManagerTimeSinceLastAction() {}

ETypedefInterfaceType SLdrAttackManagerTimeSinceLastAction::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0c04c05d); }

void SLdrAttackManagerTimeSinceLastAction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAttackManagerTimeSinceLastAction::Clone() const {
  rstl::ncrc_ptr< SLdrAttackManagerTimeSinceLastAction > copy = rstl::make_ncrc_ptr< SLdrAttackManagerTimeSinceLastAction >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAttackManagerTimeSinceLastAction::Load(SLdrAttackManagerTimeSinceLastAction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAttackManagerTimeSinceLastAction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAttackManagerTimeSinceLastAction::DeepCopyTo(const SLdrAttackManagerTimeSinceLastAction& from, SLdrAttackManagerTimeSinceLastAction& to) {
}

SLdrAttackManagerTimeSinceLastAction SLdrAttackManagerTimeSinceLastAction::MakeCopy(const SLdrAttackManagerTimeSinceLastAction& from) {
  SLdrAttackManagerTimeSinceLastAction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAttackManagerTimeSinceLastAction);
