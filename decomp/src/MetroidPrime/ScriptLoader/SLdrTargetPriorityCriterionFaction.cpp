// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionFaction.hpp"

SLdrTargetPriorityCriterionFaction::SLdrTargetPriorityCriterionFaction()
: mFaction(CDataEnumValue::Invalid()) {}

SLdrTargetPriorityCriterionFaction::~SLdrTargetPriorityCriterionFaction() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionFaction::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0ebfd6f2); }

void SLdrTargetPriorityCriterionFaction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionFaction::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionFaction > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionFaction >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionFaction::Load(SLdrTargetPriorityCriterionFaction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x45c55381:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    case 0xa30ec461:
      to.mFaction = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionFaction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x45c55381:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionFaction::DeepCopyTo(const SLdrTargetPriorityCriterionFaction& from, SLdrTargetPriorityCriterionFaction& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
  to.mFaction = from.mFaction;
}

SLdrTargetPriorityCriterionFaction SLdrTargetPriorityCriterionFaction::MakeCopy(const SLdrTargetPriorityCriterionFaction& from) {
  SLdrTargetPriorityCriterionFaction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionFaction);
