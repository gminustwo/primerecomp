// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_EnemyCountAndProximity.hpp"

SLdrCombatStateCondition_EnemyCountAndProximity::SLdrCombatStateCondition_EnemyCountAndProximity()
: mProximity(0.0f)
, mCheckProximity(false) {}

SLdrCombatStateCondition_EnemyCountAndProximity::~SLdrCombatStateCondition_EnemyCountAndProximity() {}

ETypedefInterfaceType SLdrCombatStateCondition_EnemyCountAndProximity::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2eedf359); }

void SLdrCombatStateCondition_EnemyCountAndProximity::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCombatStateCondition_EnemyCountAndProximity::Clone() const {
  rstl::ncrc_ptr< SLdrCombatStateCondition_EnemyCountAndProximity > copy = rstl::make_ncrc_ptr< SLdrCombatStateCondition_EnemyCountAndProximity >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCombatStateCondition_EnemyCountAndProximity::Load(SLdrCombatStateCondition_EnemyCountAndProximity& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd71b1fa3:
      SLdrCombatStateConditionCommonData::Load(to.mCombatStateConditionCommonData, in, context);
      break;
    case 0xdecab5ee:
      SLdrMinMaxInteger::Load(to.mMinMaxInteger, in, context);
      break;
    case 0x3a1d0b42:
      to.mProximity = in.ReadReal32();
      break;
    case 0x76303e11:
      to.mCheckProximity = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatStateCondition_EnemyCountAndProximity::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd71b1fa3:
      size += SLdrCombatStateConditionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0xdecab5ee:
      size += SLdrMinMaxInteger::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCombatStateCondition_EnemyCountAndProximity::DeepCopyTo(const SLdrCombatStateCondition_EnemyCountAndProximity& from, SLdrCombatStateCondition_EnemyCountAndProximity& to) {
  SLdrCombatStateConditionCommonData::DeepCopyTo(from.mCombatStateConditionCommonData, to.mCombatStateConditionCommonData);
  SLdrMinMaxInteger::DeepCopyTo(from.mMinMaxInteger, to.mMinMaxInteger);
  to.mProximity = from.mProximity;
  to.mCheckProximity = from.mCheckProximity;
}

SLdrCombatStateCondition_EnemyCountAndProximity SLdrCombatStateCondition_EnemyCountAndProximity::MakeCopy(const SLdrCombatStateCondition_EnemyCountAndProximity& from) {
  SLdrCombatStateCondition_EnemyCountAndProximity copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCombatStateCondition_EnemyCountAndProximity);
