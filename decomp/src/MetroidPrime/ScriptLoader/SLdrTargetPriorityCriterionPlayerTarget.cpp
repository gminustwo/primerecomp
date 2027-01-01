// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionPlayerTarget.hpp"

SLdrTargetPriorityCriterionPlayerTarget::SLdrTargetPriorityCriterionPlayerTarget() {}

SLdrTargetPriorityCriterionPlayerTarget::~SLdrTargetPriorityCriterionPlayerTarget() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionPlayerTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdbb3181f); }

void SLdrTargetPriorityCriterionPlayerTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionPlayerTarget::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionPlayerTarget > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionPlayerTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionPlayerTarget::Load(SLdrTargetPriorityCriterionPlayerTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6c882710:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionPlayerTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6c882710:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionPlayerTarget::DeepCopyTo(const SLdrTargetPriorityCriterionPlayerTarget& from, SLdrTargetPriorityCriterionPlayerTarget& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
}

SLdrTargetPriorityCriterionPlayerTarget SLdrTargetPriorityCriterionPlayerTarget::MakeCopy(const SLdrTargetPriorityCriterionPlayerTarget& from) {
  SLdrTargetPriorityCriterionPlayerTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionPlayerTarget);
