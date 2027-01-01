// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriteriaEvadeCreature.hpp"

SLdrTargetPriorityCriteriaEvadeCreature::SLdrTargetPriorityCriteriaEvadeCreature() {}

SLdrTargetPriorityCriteriaEvadeCreature::~SLdrTargetPriorityCriteriaEvadeCreature() {}

ETypedefInterfaceType SLdrTargetPriorityCriteriaEvadeCreature::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2b3c7c2a); }

void SLdrTargetPriorityCriteriaEvadeCreature::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriteriaEvadeCreature::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriteriaEvadeCreature > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriteriaEvadeCreature >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriteriaEvadeCreature::Load(SLdrTargetPriorityCriteriaEvadeCreature& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x843f54dd:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriteriaEvadeCreature::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x843f54dd:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriteriaEvadeCreature::DeepCopyTo(const SLdrTargetPriorityCriteriaEvadeCreature& from, SLdrTargetPriorityCriteriaEvadeCreature& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
}

SLdrTargetPriorityCriteriaEvadeCreature SLdrTargetPriorityCriteriaEvadeCreature::MakeCopy(const SLdrTargetPriorityCriteriaEvadeCreature& from) {
  SLdrTargetPriorityCriteriaEvadeCreature copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriteriaEvadeCreature);
