// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriteraIsTargetingMe.hpp"

SLdrTargetPriorityCriteraIsTargetingMe::SLdrTargetPriorityCriteraIsTargetingMe() {}

SLdrTargetPriorityCriteraIsTargetingMe::~SLdrTargetPriorityCriteraIsTargetingMe() {}

ETypedefInterfaceType SLdrTargetPriorityCriteraIsTargetingMe::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2207ae6b); }

void SLdrTargetPriorityCriteraIsTargetingMe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriteraIsTargetingMe::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriteraIsTargetingMe > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriteraIsTargetingMe >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriteraIsTargetingMe::Load(SLdrTargetPriorityCriteraIsTargetingMe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3722626f:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriteraIsTargetingMe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3722626f:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriteraIsTargetingMe::DeepCopyTo(const SLdrTargetPriorityCriteraIsTargetingMe& from, SLdrTargetPriorityCriteraIsTargetingMe& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
}

SLdrTargetPriorityCriteraIsTargetingMe SLdrTargetPriorityCriteraIsTargetingMe::MakeCopy(const SLdrTargetPriorityCriteraIsTargetingMe& from) {
  SLdrTargetPriorityCriteraIsTargetingMe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriteraIsTargetingMe);
