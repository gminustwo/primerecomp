// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionArmor.hpp"

SLdrTargetPriorityCriterionArmor::SLdrTargetPriorityCriterionArmor() {}

SLdrTargetPriorityCriterionArmor::~SLdrTargetPriorityCriterionArmor() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionArmor::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb3020202); }

void SLdrTargetPriorityCriterionArmor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionArmor::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionArmor > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionArmor >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionArmor::Load(SLdrTargetPriorityCriterionArmor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x66e2ee93:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionArmor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x66e2ee93:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionArmor::DeepCopyTo(const SLdrTargetPriorityCriterionArmor& from, SLdrTargetPriorityCriterionArmor& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
}

SLdrTargetPriorityCriterionArmor SLdrTargetPriorityCriterionArmor::MakeCopy(const SLdrTargetPriorityCriterionArmor& from) {
  SLdrTargetPriorityCriterionArmor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionArmor);
