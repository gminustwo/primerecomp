// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCounterAdapter.hpp"

SLdrCounterAdapter::SLdrCounterAdapter() {}

SLdrCounterAdapter::~SLdrCounterAdapter() {}

void SLdrCounterAdapter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCounterAdapter::Load(SLdrCounterAdapter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b1839b6:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCounterAdapter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b1839b6:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCounterAdapter::DeepCopyTo(const SLdrCounterAdapter& from, SLdrCounterAdapter& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrCounterAdapter SLdrCounterAdapter::MakeCopy(const SLdrCounterAdapter& from) {
  SLdrCounterAdapter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCounterAdapter);
