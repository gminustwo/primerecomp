// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionCollection.hpp"

SLdrCreatureActionCollection::SLdrCreatureActionCollection()
: mId(CDataEnumValue::Invalid()) {}

SLdrCreatureActionCollection::~SLdrCreatureActionCollection() {}

void SLdrCreatureActionCollection::Load(SLdrCreatureActionCollection& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x88fe9433:
      to.mId = CDataEnumValue(in);
      break;
    case 0xb157d3a5:
      NScriptLoader::LoadTypedefs(to.mActions, in, context);
      break;
    case 0x21bae343:
      to.mSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionCollection::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb157d3a5:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x21bae343:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionCollection::DeepCopyTo(const SLdrCreatureActionCollection& from, SLdrCreatureActionCollection& to) {
  to.mId = from.mId;
  NScriptLoader::DeepCopy(from.mActions, to.mActions);
  NScriptLoader::DeepCopy(from.mSelector, to.mSelector);
}

SLdrCreatureActionCollection SLdrCreatureActionCollection::MakeCopy(const SLdrCreatureActionCollection& from) {
  SLdrCreatureActionCollection copy;
  DeepCopyTo(from, copy);
  return copy;
}
