// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuItemsDefinition.hpp"

SLdrDebugMenuItemsDefinition::SLdrDebugMenuItemsDefinition()
: x30_(false) {}

SLdrDebugMenuItemsDefinition::~SLdrDebugMenuItemsDefinition() {}

void SLdrDebugMenuItemsDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDebugMenuItemsDefinition::Load(SLdrDebugMenuItemsDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3c641e3b:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x0333e0e4:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebugMenuItemsDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3c641e3b:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIDebugMenuData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDebugMenuItemsDefinition::DeepCopyTo(const SLdrDebugMenuItemsDefinition& from, SLdrDebugMenuItemsDefinition& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrDebugMenuItemsDefinition SLdrDebugMenuItemsDefinition::MakeCopy(const SLdrDebugMenuItemsDefinition& from) {
  SLdrDebugMenuItemsDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDebugMenuItemsDefinition);
