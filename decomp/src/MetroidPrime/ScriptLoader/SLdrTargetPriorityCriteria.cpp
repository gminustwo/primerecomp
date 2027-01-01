// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriteria.hpp"

SLdrTargetPriorityCriteria::SLdrTargetPriorityCriteria() {}

SLdrTargetPriorityCriteria::~SLdrTargetPriorityCriteria() {}

void SLdrTargetPriorityCriteria::Load(SLdrTargetPriorityCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7dc0e4cc:
      NScriptLoader::LoadTypedefs(to.x0_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7dc0e4cc:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrITargetPriorityCriterion > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriteria::DeepCopyTo(const SLdrTargetPriorityCriteria& from, SLdrTargetPriorityCriteria& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
}

SLdrTargetPriorityCriteria SLdrTargetPriorityCriteria::MakeCopy(const SLdrTargetPriorityCriteria& from) {
  SLdrTargetPriorityCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}
