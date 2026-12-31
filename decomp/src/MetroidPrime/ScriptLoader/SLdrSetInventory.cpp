// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSetInventory.hpp"

SLdrSetInventory::SLdrSetInventory() {}

SLdrSetInventory::~SLdrSetInventory() {}

void SLdrSetInventory::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSetInventory::Load(SLdrSetInventory& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5511c2b4:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSetInventory::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5511c2b4:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSetInventory::DeepCopyTo(const SLdrSetInventory& from, SLdrSetInventory& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrSetInventory SLdrSetInventory::MakeCopy(const SLdrSetInventory& from) {
  SLdrSetInventory copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSetInventory);
