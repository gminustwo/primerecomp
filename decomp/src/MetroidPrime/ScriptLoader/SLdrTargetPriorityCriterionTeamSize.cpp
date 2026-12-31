// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionTeamSize.hpp"

SLdrTargetPriorityCriterionTeamSize::SLdrTargetPriorityCriterionTeamSize() {}

SLdrTargetPriorityCriterionTeamSize::~SLdrTargetPriorityCriterionTeamSize() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionTeamSize::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xeb76a74e); }

void SLdrTargetPriorityCriterionTeamSize::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionTeamSize::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionTeamSize > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionTeamSize >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionTeamSize::Load(SLdrTargetPriorityCriterionTeamSize& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeabb1653:
      SLdrTeamSizeTargetPriorityModifiers::Load(to.mPlayerModifiers, in, context);
      break;
    case 0x6942dc4f:
      SLdrTeamSizeTargetPriorityModifiers::Load(to.mAiModifiers, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionTeamSize::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeabb1653:
      size += SLdrTeamSizeTargetPriorityModifiers::CalculateAllocatedMemorySize(in);
      break;
    case 0x6942dc4f:
      size += SLdrTeamSizeTargetPriorityModifiers::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionTeamSize::DeepCopyTo(const SLdrTargetPriorityCriterionTeamSize& from, SLdrTargetPriorityCriterionTeamSize& to) {
  SLdrTeamSizeTargetPriorityModifiers::DeepCopyTo(from.mPlayerModifiers, to.mPlayerModifiers);
  SLdrTeamSizeTargetPriorityModifiers::DeepCopyTo(from.mAiModifiers, to.mAiModifiers);
}

SLdrTargetPriorityCriterionTeamSize SLdrTargetPriorityCriterionTeamSize::MakeCopy(const SLdrTargetPriorityCriterionTeamSize& from) {
  SLdrTargetPriorityCriterionTeamSize copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionTeamSize);
