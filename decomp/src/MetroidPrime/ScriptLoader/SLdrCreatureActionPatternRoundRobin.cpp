// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionPatternRoundRobin.hpp"

SLdrCreatureActionPatternRoundRobin::SLdrCreatureActionPatternRoundRobin() {}

SLdrCreatureActionPatternRoundRobin::~SLdrCreatureActionPatternRoundRobin() {}

ETypedefInterfaceType SLdrCreatureActionPatternRoundRobin::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa74dc8d0); }

void SLdrCreatureActionPatternRoundRobin::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionPatternRoundRobin::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionPatternRoundRobin > copy = rstl::make_ncrc_ptr< SLdrCreatureActionPatternRoundRobin >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionPatternRoundRobin::Load(SLdrCreatureActionPatternRoundRobin& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3b2bb976:
      SLdrCommonActionData::Load(to.mCommonActionData, in, context);
      break;
    case 0x6751620c:
      NScriptLoader::LoadTypedefs(to.mActions, in, context);
      break;
    case 0x73c4e0ba:
      to.mSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionPatternRoundRobin::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3b2bb976:
      size += SLdrCommonActionData::CalculateAllocatedMemorySize(in);
      break;
    case 0x6751620c:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x73c4e0ba:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionPatternRoundRobin::DeepCopyTo(const SLdrCreatureActionPatternRoundRobin& from, SLdrCreatureActionPatternRoundRobin& to) {
  SLdrCommonActionData::DeepCopyTo(from.mCommonActionData, to.mCommonActionData);
  NScriptLoader::DeepCopy(from.mActions, to.mActions);
  NScriptLoader::DeepCopy(from.mSelector, to.mSelector);
}

SLdrCreatureActionPatternRoundRobin SLdrCreatureActionPatternRoundRobin::MakeCopy(const SLdrCreatureActionPatternRoundRobin& from) {
  SLdrCreatureActionPatternRoundRobin copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionPatternRoundRobin);
