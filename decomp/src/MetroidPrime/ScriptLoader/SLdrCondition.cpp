// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCondition.hpp"

SLdrCondition::SLdrCondition()
: x30_(ELdrConditionEntity(0))
, x34_(ELdrConditionEntity(0)) {}

SLdrCondition::~SLdrCondition() {}

void SLdrCondition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCondition::Load(SLdrCondition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bb00fa3:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0xf6fc9e12:
      to.x30_ = LdrToEnum_ConditionEntity(in);
      break;
    case 0xae8b4d24:
      to.x34_ = LdrToEnum_ConditionEntity(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCondition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bb00fa3:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIScriptCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCondition::DeepCopyTo(const SLdrCondition& from, SLdrCondition& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
}

SLdrCondition SLdrCondition::MakeCopy(const SLdrCondition& from) {
  SLdrCondition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCondition);
