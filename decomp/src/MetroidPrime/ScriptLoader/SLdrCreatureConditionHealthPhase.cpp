// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionHealthPhase.hpp"

SLdrCreatureConditionHealthPhase::SLdrCreatureConditionHealthPhase()
: mCreatureCondition_Participant(ELdrCreatureCondition_Participant(0))
, mCreatureCondition_ComparisonType(ELdrCreatureCondition_ComparisonType(0))
, mPhase(1) {}

SLdrCreatureConditionHealthPhase::~SLdrCreatureConditionHealthPhase() {}

ETypedefInterfaceType SLdrCreatureConditionHealthPhase::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1c4dfc86); }

void SLdrCreatureConditionHealthPhase::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionHealthPhase::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionHealthPhase > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionHealthPhase >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionHealthPhase::Load(SLdrCreatureConditionHealthPhase& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe79b446a:
      to.mCreatureCondition_Participant = LdrToEnum_CreatureCondition_Participant(in);
      break;
    case 0x3ba4c5f9:
      to.mCreatureCondition_ComparisonType = LdrToEnum_CreatureCondition_ComparisonType(in);
      break;
    case 0x5631c9d3:
      to.mPhase = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionHealthPhase::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionHealthPhase::DeepCopyTo(const SLdrCreatureConditionHealthPhase& from, SLdrCreatureConditionHealthPhase& to) {
  to.mCreatureCondition_Participant = from.mCreatureCondition_Participant;
  to.mCreatureCondition_ComparisonType = from.mCreatureCondition_ComparisonType;
  to.mPhase = from.mPhase;
}

SLdrCreatureConditionHealthPhase SLdrCreatureConditionHealthPhase::MakeCopy(const SLdrCreatureConditionHealthPhase& from) {
  SLdrCreatureConditionHealthPhase copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionHealthPhase);
