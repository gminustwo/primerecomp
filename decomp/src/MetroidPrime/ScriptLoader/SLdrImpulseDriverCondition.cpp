// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrImpulseDriverCondition.hpp"

SLdrImpulseDriverCondition::SLdrImpulseDriverCondition()
: mThreshold(0.0f)
, mImpulseDriverConditionThresholdDirection(ELdrImpulseDriverConditionThresholdDirection(0)) {}

SLdrImpulseDriverCondition::~SLdrImpulseDriverCondition() {}

void SLdrImpulseDriverCondition::Load(SLdrImpulseDriverCondition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6a6ed9df:
      to.mThreshold = in.ReadReal32();
      break;
    case 0x98e20b52:
      to.mImpulseDriverConditionThresholdDirection = LdrToEnum_ImpulseDriverConditionThresholdDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrImpulseDriverCondition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrImpulseDriverCondition::DeepCopyTo(const SLdrImpulseDriverCondition& from, SLdrImpulseDriverCondition& to) {
  to.mThreshold = from.mThreshold;
  to.mImpulseDriverConditionThresholdDirection = from.mImpulseDriverConditionThresholdDirection;
}

SLdrImpulseDriverCondition SLdrImpulseDriverCondition::MakeCopy(const SLdrImpulseDriverCondition& from) {
  SLdrImpulseDriverCondition copy;
  DeepCopyTo(from, copy);
  return copy;
}
