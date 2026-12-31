// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrObjectSelector.hpp"

SLdrObjectSelector::SLdrObjectSelector()
: x18_(false) {}

SLdrObjectSelector::~SLdrObjectSelector() {}

void SLdrObjectSelector::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrObjectSelector::Load(SLdrObjectSelector& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5e0da109:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xcea78745:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrObjectSelector::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5e0da109:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrObjectSelector::DeepCopyTo(const SLdrObjectSelector& from, SLdrObjectSelector& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
}

SLdrObjectSelector SLdrObjectSelector::MakeCopy(const SLdrObjectSelector& from) {
  SLdrObjectSelector copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrObjectSelector);
