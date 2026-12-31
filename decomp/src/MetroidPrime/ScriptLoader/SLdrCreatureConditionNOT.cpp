// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionNOT.hpp"

SLdrCreatureConditionNOT::SLdrCreatureConditionNOT() {}

SLdrCreatureConditionNOT::~SLdrCreatureConditionNOT() {}

ETypedefInterfaceType SLdrCreatureConditionNOT::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x19e71fda); }

void SLdrCreatureConditionNOT::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionNOT::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionNOT > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionNOT >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionNOT::Load(SLdrCreatureConditionNOT& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa1fd9478:
      to.mCondition = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionNOT::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa1fd9478:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionNOT::DeepCopyTo(const SLdrCreatureConditionNOT& from, SLdrCreatureConditionNOT& to) {
  NScriptLoader::DeepCopy(from.mCondition, to.mCondition);
}

SLdrCreatureConditionNOT SLdrCreatureConditionNOT::MakeCopy(const SLdrCreatureConditionNOT& from) {
  SLdrCreatureConditionNOT copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionNOT);
