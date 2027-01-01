// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_TargetProximity.hpp"

SLdrCombatStateCondition_TargetProximity::SLdrCombatStateCondition_TargetProximity()
: xc_(0) {}

SLdrCombatStateCondition_TargetProximity::~SLdrCombatStateCondition_TargetProximity() {}

ETypedefInterfaceType SLdrCombatStateCondition_TargetProximity::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf3f4fbad); }

void SLdrCombatStateCondition_TargetProximity::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCombatStateCondition_TargetProximity::Clone() const {
  rstl::ncrc_ptr< SLdrCombatStateCondition_TargetProximity > copy = rstl::make_ncrc_ptr< SLdrCombatStateCondition_TargetProximity >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCombatStateCondition_TargetProximity::Load(SLdrCombatStateCondition_TargetProximity& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b886676:
      SLdrCombatStateConditionCommonData::Load(to.mCombatStateConditionCommonData, in, context);
      break;
    case 0x8775bf76:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatStateCondition_TargetProximity::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b886676:
      size += SLdrCombatStateConditionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCombatStateCondition_TargetProximity::DeepCopyTo(const SLdrCombatStateCondition_TargetProximity& from, SLdrCombatStateCondition_TargetProximity& to) {
  SLdrCombatStateConditionCommonData::DeepCopyTo(from.mCombatStateConditionCommonData, to.mCombatStateConditionCommonData);
  to.xc_ = from.xc_;
}

SLdrCombatStateCondition_TargetProximity SLdrCombatStateCondition_TargetProximity::MakeCopy(const SLdrCombatStateCondition_TargetProximity& from) {
  SLdrCombatStateCondition_TargetProximity copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCombatStateCondition_TargetProximity);
