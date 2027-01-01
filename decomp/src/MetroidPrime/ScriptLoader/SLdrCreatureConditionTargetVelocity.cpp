// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionTargetVelocity.hpp"

SLdrCreatureConditionTargetVelocity::SLdrCreatureConditionTargetVelocity()
: mCreatureCondition_TargetVelocityQuery(ELdrCreatureCondition_TargetVelocityQuery(0))
, mMaxAngle(9e+01f) {}

SLdrCreatureConditionTargetVelocity::~SLdrCreatureConditionTargetVelocity() {}

ETypedefInterfaceType SLdrCreatureConditionTargetVelocity::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x974d5d66); }

void SLdrCreatureConditionTargetVelocity::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionTargetVelocity::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionTargetVelocity > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionTargetVelocity >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionTargetVelocity::Load(SLdrCreatureConditionTargetVelocity& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9a3a72ae:
      to.mCreatureCondition_TargetVelocityQuery = LdrToEnum_CreatureCondition_TargetVelocityQuery(in);
      break;
    case 0x16af5223:
      to.mMaxAngle = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionTargetVelocity::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionTargetVelocity::DeepCopyTo(const SLdrCreatureConditionTargetVelocity& from, SLdrCreatureConditionTargetVelocity& to) {
  to.mCreatureCondition_TargetVelocityQuery = from.mCreatureCondition_TargetVelocityQuery;
  to.mMaxAngle = from.mMaxAngle;
}

SLdrCreatureConditionTargetVelocity SLdrCreatureConditionTargetVelocity::MakeCopy(const SLdrCreatureConditionTargetVelocity& from) {
  SLdrCreatureConditionTargetVelocity copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionTargetVelocity);
