// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionHealth.hpp"

SLdrScriptConditionHealth::SLdrScriptConditionHealth()
: mRelationalOperator(ELdrRelationalOperator(0))
, mValue(0.0f)
, mIsFraction(false) {}

SLdrScriptConditionHealth::~SLdrScriptConditionHealth() {}

ETypedefInterfaceType SLdrScriptConditionHealth::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x11f02c93); }

void SLdrScriptConditionHealth::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionHealth::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionHealth > copy = rstl::make_ncrc_ptr< SLdrScriptConditionHealth >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionHealth::Load(SLdrScriptConditionHealth& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6766d2d9:
      to.mRelationalOperator = LdrToEnum_RelationalOperator(in);
      break;
    case 0xcfa5cd61:
      to.mValue = in.ReadReal32();
      break;
    case 0x649434de:
      to.mIsFraction = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionHealth::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptConditionHealth::DeepCopyTo(const SLdrScriptConditionHealth& from, SLdrScriptConditionHealth& to) {
  to.mRelationalOperator = from.mRelationalOperator;
  to.mValue = from.mValue;
  to.mIsFraction = from.mIsFraction;
}

SLdrScriptConditionHealth SLdrScriptConditionHealth::MakeCopy(const SLdrScriptConditionHealth& from) {
  SLdrScriptConditionHealth copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionHealth);
