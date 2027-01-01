// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

SLdrTargetPriorityCriterionCommonData::SLdrTargetPriorityCriterionCommonData()
: mWeight(1e+01f) {}

SLdrTargetPriorityCriterionCommonData::~SLdrTargetPriorityCriterionCommonData() {}

void SLdrTargetPriorityCriterionCommonData::Load(SLdrTargetPriorityCriterionCommonData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5418d7d0:
      to.mWeight = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetPriorityCriterionCommonData::DeepCopyTo(const SLdrTargetPriorityCriterionCommonData& from, SLdrTargetPriorityCriterionCommonData& to) {
  to.mWeight = from.mWeight;
}

SLdrTargetPriorityCriterionCommonData SLdrTargetPriorityCriterionCommonData::MakeCopy(const SLdrTargetPriorityCriterionCommonData& from) {
  SLdrTargetPriorityCriterionCommonData copy;
  DeepCopyTo(from, copy);
  return copy;
}
