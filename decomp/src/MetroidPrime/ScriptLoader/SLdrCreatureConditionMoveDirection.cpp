// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionMoveDirection.hpp"

SLdrCreatureConditionMoveDirection::SLdrCreatureConditionMoveDirection()
: mMovementDirection(ELdrMovementDirection(0)) {}

SLdrCreatureConditionMoveDirection::~SLdrCreatureConditionMoveDirection() {}

ETypedefInterfaceType SLdrCreatureConditionMoveDirection::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8c7db178); }

void SLdrCreatureConditionMoveDirection::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionMoveDirection::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionMoveDirection > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionMoveDirection >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionMoveDirection::Load(SLdrCreatureConditionMoveDirection& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x12fb6f1d:
      to.mMovementDirection = LdrToEnum_MovementDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionMoveDirection::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionMoveDirection::DeepCopyTo(const SLdrCreatureConditionMoveDirection& from, SLdrCreatureConditionMoveDirection& to) {
  to.mMovementDirection = from.mMovementDirection;
}

SLdrCreatureConditionMoveDirection SLdrCreatureConditionMoveDirection::MakeCopy(const SLdrCreatureConditionMoveDirection& from) {
  SLdrCreatureConditionMoveDirection copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionMoveDirection);
