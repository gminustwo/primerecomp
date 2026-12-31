// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionDamagedBy.hpp"

SLdrTargetPriorityCriterionDamagedBy::SLdrTargetPriorityCriterionDamagedBy()
: mMaxTime(2.0f) {}

SLdrTargetPriorityCriterionDamagedBy::~SLdrTargetPriorityCriterionDamagedBy() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionDamagedBy::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x87260a27); }

void SLdrTargetPriorityCriterionDamagedBy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionDamagedBy::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionDamagedBy > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionDamagedBy >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionDamagedBy::Load(SLdrTargetPriorityCriterionDamagedBy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe28cfbdb:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    case 0x12b9d381:
      to.mMaxTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionDamagedBy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe28cfbdb:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionDamagedBy::DeepCopyTo(const SLdrTargetPriorityCriterionDamagedBy& from, SLdrTargetPriorityCriterionDamagedBy& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
  to.mMaxTime = from.mMaxTime;
}

SLdrTargetPriorityCriterionDamagedBy SLdrTargetPriorityCriterionDamagedBy::MakeCopy(const SLdrTargetPriorityCriterionDamagedBy& from) {
  SLdrTargetPriorityCriterionDamagedBy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionDamagedBy);
