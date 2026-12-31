// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionScriptedOverride.hpp"

SLdrTargetPriorityCriterionScriptedOverride::SLdrTargetPriorityCriterionScriptedOverride() {}

SLdrTargetPriorityCriterionScriptedOverride::~SLdrTargetPriorityCriterionScriptedOverride() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionScriptedOverride::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9d60e6c6); }

void SLdrTargetPriorityCriterionScriptedOverride::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionScriptedOverride::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionScriptedOverride > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionScriptedOverride >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionScriptedOverride::Load(SLdrTargetPriorityCriterionScriptedOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3e5e0b7b:
      SLdrTargetPriorityCriterionCommonData::Load(to.mPriority2, in, context);
      break;
    case 0x08dab79c:
      SLdrTargetPriorityCriterionCommonData::Load(to.mPriority1, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionScriptedOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3e5e0b7b:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x08dab79c:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionScriptedOverride::DeepCopyTo(const SLdrTargetPriorityCriterionScriptedOverride& from, SLdrTargetPriorityCriterionScriptedOverride& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mPriority2, to.mPriority2);
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mPriority1, to.mPriority1);
}

SLdrTargetPriorityCriterionScriptedOverride SLdrTargetPriorityCriterionScriptedOverride::MakeCopy(const SLdrTargetPriorityCriterionScriptedOverride& from) {
  SLdrTargetPriorityCriterionScriptedOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionScriptedOverride);
