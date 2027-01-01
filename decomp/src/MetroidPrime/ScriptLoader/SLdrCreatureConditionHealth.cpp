// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionHealth.hpp"

SLdrCreatureConditionHealth::SLdrCreatureConditionHealth()
: mCreatureCondition_Participant(ELdrCreatureCondition_Participant(0))
, mCreatureCondition_ComparisonType(ELdrCreatureCondition_ComparisonType(3))
, mValue(3.0f)
, mIsFraction(false) {}

SLdrCreatureConditionHealth::~SLdrCreatureConditionHealth() {}

ETypedefInterfaceType SLdrCreatureConditionHealth::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd57c1798); }

void SLdrCreatureConditionHealth::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionHealth::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionHealth > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionHealth >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionHealth::Load(SLdrCreatureConditionHealth& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x21d4c68e:
      to.mCreatureCondition_Participant = LdrToEnum_CreatureCondition_Participant(in);
      break;
    case 0x652f4196:
      to.mCreatureCondition_ComparisonType = LdrToEnum_CreatureCondition_ComparisonType(in);
      break;
    case 0xb1327f56:
      to.mValue = in.ReadReal32();
      break;
    case 0xca4214cb:
      to.mIsFraction = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionHealth::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionHealth::DeepCopyTo(const SLdrCreatureConditionHealth& from, SLdrCreatureConditionHealth& to) {
  to.mCreatureCondition_Participant = from.mCreatureCondition_Participant;
  to.mCreatureCondition_ComparisonType = from.mCreatureCondition_ComparisonType;
  to.mValue = from.mValue;
  to.mIsFraction = from.mIsFraction;
}

SLdrCreatureConditionHealth SLdrCreatureConditionHealth::MakeCopy(const SLdrCreatureConditionHealth& from) {
  SLdrCreatureConditionHealth copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionHealth);
