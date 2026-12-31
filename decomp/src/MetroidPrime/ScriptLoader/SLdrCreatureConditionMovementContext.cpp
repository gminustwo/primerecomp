// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionMovementContext.hpp"

SLdrCreatureConditionMovementContext::SLdrCreatureConditionMovementContext()
: mMovementContext(ELdrMovementContext(0)) {}

SLdrCreatureConditionMovementContext::~SLdrCreatureConditionMovementContext() {}

ETypedefInterfaceType SLdrCreatureConditionMovementContext::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd988ff87); }

void SLdrCreatureConditionMovementContext::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionMovementContext::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionMovementContext > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionMovementContext >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionMovementContext::Load(SLdrCreatureConditionMovementContext& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa8e1022b:
      to.mMovementContext = LdrToEnum_MovementContext(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionMovementContext::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionMovementContext::DeepCopyTo(const SLdrCreatureConditionMovementContext& from, SLdrCreatureConditionMovementContext& to) {
  to.mMovementContext = from.mMovementContext;
}

SLdrCreatureConditionMovementContext SLdrCreatureConditionMovementContext::MakeCopy(const SLdrCreatureConditionMovementContext& from) {
  SLdrCreatureConditionMovementContext copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionMovementContext);
