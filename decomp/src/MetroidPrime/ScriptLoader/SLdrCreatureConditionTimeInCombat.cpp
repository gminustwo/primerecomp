// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionTimeInCombat.hpp"

SLdrCreatureConditionTimeInCombat::SLdrCreatureConditionTimeInCombat()
: mCreatureCondition_Participant(ELdrCreatureCondition_Participant(0))
, mCreatureCondition_ComparisonType(ELdrCreatureCondition_ComparisonType(4))
, mTime(1e+01f)
, mMaxTime(15.0f)
, mRandomTime(false) {}

SLdrCreatureConditionTimeInCombat::~SLdrCreatureConditionTimeInCombat() {}

ETypedefInterfaceType SLdrCreatureConditionTimeInCombat::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfa3e613d); }

void SLdrCreatureConditionTimeInCombat::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionTimeInCombat::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionTimeInCombat > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionTimeInCombat >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionTimeInCombat::Load(SLdrCreatureConditionTimeInCombat& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8d993959:
      to.mCreatureCondition_Participant = LdrToEnum_CreatureCondition_Participant(in);
      break;
    case 0x933379ff:
      to.mCreatureCondition_ComparisonType = LdrToEnum_CreatureCondition_ComparisonType(in);
      break;
    case 0xc5181c9c:
      to.mTime = in.ReadReal32();
      break;
    case 0x2d62cab2:
      to.mMaxTime = in.ReadReal32();
      break;
    case 0xeca6e6e7:
      to.mRandomTime = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionTimeInCombat::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionTimeInCombat::DeepCopyTo(const SLdrCreatureConditionTimeInCombat& from, SLdrCreatureConditionTimeInCombat& to) {
  to.mCreatureCondition_Participant = from.mCreatureCondition_Participant;
  to.mCreatureCondition_ComparisonType = from.mCreatureCondition_ComparisonType;
  to.mTime = from.mTime;
  to.mMaxTime = from.mMaxTime;
  to.mRandomTime = from.mRandomTime;
}

SLdrCreatureConditionTimeInCombat SLdrCreatureConditionTimeInCombat::MakeCopy(const SLdrCreatureConditionTimeInCombat& from) {
  SLdrCreatureConditionTimeInCombat copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionTimeInCombat);
