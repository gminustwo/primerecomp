// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureSecondaryActions.hpp"

SLdrCreatureSecondaryActions::SLdrCreatureSecondaryActions() {}

SLdrCreatureSecondaryActions::~SLdrCreatureSecondaryActions() {}

void SLdrCreatureSecondaryActions::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureSecondaryActions::Load(SLdrCreatureSecondaryActions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xccd99cbf:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0xa300c9d5:
      to.x30_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureSecondaryActions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xccd99cbf:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0xa300c9d5:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureSecondaryActions::DeepCopyTo(const SLdrCreatureSecondaryActions& from, SLdrCreatureSecondaryActions& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
}

SLdrCreatureSecondaryActions SLdrCreatureSecondaryActions::MakeCopy(const SLdrCreatureSecondaryActions& from) {
  SLdrCreatureSecondaryActions copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureSecondaryActions);
