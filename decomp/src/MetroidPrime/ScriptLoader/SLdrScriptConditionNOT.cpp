// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionNOT.hpp"

SLdrScriptConditionNOT::SLdrScriptConditionNOT() {}

SLdrScriptConditionNOT::~SLdrScriptConditionNOT() {}

ETypedefInterfaceType SLdrScriptConditionNOT::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd7f69652); }

void SLdrScriptConditionNOT::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionNOT::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionNOT > copy = rstl::make_ncrc_ptr< SLdrScriptConditionNOT >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionNOT::Load(SLdrScriptConditionNOT& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7d740f21:
      to.mCondition = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionNOT::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7d740f21:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptConditionNOT::DeepCopyTo(const SLdrScriptConditionNOT& from, SLdrScriptConditionNOT& to) {
  NScriptLoader::DeepCopy(from.mCondition, to.mCondition);
}

SLdrScriptConditionNOT SLdrScriptConditionNOT::MakeCopy(const SLdrScriptConditionNOT& from) {
  SLdrScriptConditionNOT copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionNOT);
