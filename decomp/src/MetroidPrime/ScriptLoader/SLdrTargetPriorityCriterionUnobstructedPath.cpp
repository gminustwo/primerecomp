// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionUnobstructedPath.hpp"

SLdrTargetPriorityCriterionUnobstructedPath::SLdrTargetPriorityCriterionUnobstructedPath() {}

SLdrTargetPriorityCriterionUnobstructedPath::~SLdrTargetPriorityCriterionUnobstructedPath() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionUnobstructedPath::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8751ff7c); }

void SLdrTargetPriorityCriterionUnobstructedPath::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionUnobstructedPath::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionUnobstructedPath > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionUnobstructedPath >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionUnobstructedPath::Load(SLdrTargetPriorityCriterionUnobstructedPath& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x453b31c2:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionUnobstructedPath::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x453b31c2:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionUnobstructedPath::DeepCopyTo(const SLdrTargetPriorityCriterionUnobstructedPath& from, SLdrTargetPriorityCriterionUnobstructedPath& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
}

SLdrTargetPriorityCriterionUnobstructedPath SLdrTargetPriorityCriterionUnobstructedPath::MakeCopy(const SLdrTargetPriorityCriterionUnobstructedPath& from) {
  SLdrTargetPriorityCriterionUnobstructedPath copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionUnobstructedPath);
