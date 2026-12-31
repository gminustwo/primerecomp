// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionHealthDamagePreventedByArmor.hpp"

SLdrCreatureConditionHealthDamagePreventedByArmor::SLdrCreatureConditionHealthDamagePreventedByArmor()
: mCreatureCondition_ComparisonType(ELdrCreatureCondition_ComparisonType(3))
, mValue(0.0f)
, mIsFraction(false) {}

SLdrCreatureConditionHealthDamagePreventedByArmor::~SLdrCreatureConditionHealthDamagePreventedByArmor() {}

ETypedefInterfaceType SLdrCreatureConditionHealthDamagePreventedByArmor::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfb1b9078); }

void SLdrCreatureConditionHealthDamagePreventedByArmor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionHealthDamagePreventedByArmor::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionHealthDamagePreventedByArmor > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionHealthDamagePreventedByArmor >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionHealthDamagePreventedByArmor::Load(SLdrCreatureConditionHealthDamagePreventedByArmor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf47f05d0:
      to.mCreatureCondition_ComparisonType = LdrToEnum_CreatureCondition_ComparisonType(in);
      break;
    case 0xc3ec43d1:
      to.mValue = in.ReadReal32();
      break;
    case 0xc04a4d92:
      to.mIsFraction = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionHealthDamagePreventedByArmor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionHealthDamagePreventedByArmor::DeepCopyTo(const SLdrCreatureConditionHealthDamagePreventedByArmor& from, SLdrCreatureConditionHealthDamagePreventedByArmor& to) {
  to.mCreatureCondition_ComparisonType = from.mCreatureCondition_ComparisonType;
  to.mValue = from.mValue;
  to.mIsFraction = from.mIsFraction;
}

SLdrCreatureConditionHealthDamagePreventedByArmor SLdrCreatureConditionHealthDamagePreventedByArmor::MakeCopy(const SLdrCreatureConditionHealthDamagePreventedByArmor& from) {
  SLdrCreatureConditionHealthDamagePreventedByArmor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionHealthDamagePreventedByArmor);
