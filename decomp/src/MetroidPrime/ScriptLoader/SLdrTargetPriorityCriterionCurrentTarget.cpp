// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCurrentTarget.hpp"

SLdrTargetPriorityCriterionCurrentTarget::SLdrTargetPriorityCriterionCurrentTarget() {}

SLdrTargetPriorityCriterionCurrentTarget::~SLdrTargetPriorityCriterionCurrentTarget() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionCurrentTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2961d003); }

void SLdrTargetPriorityCriterionCurrentTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionCurrentTarget::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionCurrentTarget > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionCurrentTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionCurrentTarget::Load(SLdrTargetPriorityCriterionCurrentTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x476726fd:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionCurrentTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x476726fd:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionCurrentTarget::DeepCopyTo(const SLdrTargetPriorityCriterionCurrentTarget& from, SLdrTargetPriorityCriterionCurrentTarget& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
}

SLdrTargetPriorityCriterionCurrentTarget SLdrTargetPriorityCriterionCurrentTarget::MakeCopy(const SLdrTargetPriorityCriterionCurrentTarget& from) {
  SLdrTargetPriorityCriterionCurrentTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionCurrentTarget);
