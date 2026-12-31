// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameControlsContainer.hpp"

SLdrGameControlsContainer::SLdrGameControlsContainer() {}

SLdrGameControlsContainer::~SLdrGameControlsContainer() {}

void SLdrGameControlsContainer::Load(SLdrGameControlsContainer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7f229334:
      NScriptLoader::LoadStructures(to.x0_, in, context);
      break;
    case 0x0e111432:
      NScriptLoader::LoadValues(to.x28_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameControlsContainer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7f229334:
      NScriptLoader::AddListSize< SLdrGameControls >(size, in);
      break;
    case 0x0e111432:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGameControlsContainer::DeepCopyTo(const SLdrGameControlsContainer& from, SLdrGameControlsContainer& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x28_ = from.x28_;
}

SLdrGameControlsContainer SLdrGameControlsContainer::MakeCopy(const SLdrGameControlsContainer& from) {
  SLdrGameControlsContainer copy;
  DeepCopyTo(from, copy);
  return copy;
}
