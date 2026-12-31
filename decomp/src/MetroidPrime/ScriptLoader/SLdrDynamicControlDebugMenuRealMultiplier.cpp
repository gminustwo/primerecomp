// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuRealMultiplier.hpp"

SLdrDynamicControlDebugMenuRealMultiplier::SLdrDynamicControlDebugMenuRealMultiplier()
: mName(rstl::string_l("Controller/Control Scheme/Example/Entry"))
, mAddToDebugMenu(false) {}

SLdrDynamicControlDebugMenuRealMultiplier::~SLdrDynamicControlDebugMenuRealMultiplier() {}

ETypedefInterfaceType SLdrDynamicControlDebugMenuRealMultiplier::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc918d2d1); }

void SLdrDynamicControlDebugMenuRealMultiplier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlDebugMenuRealMultiplier::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlDebugMenuRealMultiplier > copy = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuRealMultiplier >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlDebugMenuRealMultiplier::Load(SLdrDynamicControlDebugMenuRealMultiplier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4b98a408:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x09b04435:
      to.mMenuData = NScriptLoader::LoadTypedef< SLdrDebugMenuDataReal >(in, context);
      break;
    case 0x6f2b88ff:
      to.mControl = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x1923b286:
      to.mAddToDebugMenu = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlDebugMenuRealMultiplier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x09b04435:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x6f2b88ff:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlDebugMenuRealMultiplier::DeepCopyTo(const SLdrDynamicControlDebugMenuRealMultiplier& from, SLdrDynamicControlDebugMenuRealMultiplier& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.mMenuData, to.mMenuData);
  NScriptLoader::DeepCopy(from.mControl, to.mControl);
  to.mAddToDebugMenu = from.mAddToDebugMenu;
}

SLdrDynamicControlDebugMenuRealMultiplier SLdrDynamicControlDebugMenuRealMultiplier::MakeCopy(const SLdrDynamicControlDebugMenuRealMultiplier& from) {
  SLdrDynamicControlDebugMenuRealMultiplier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlDebugMenuRealMultiplier);
