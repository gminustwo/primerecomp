// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataMenu.hpp"

SLdrDebugMenuDataMenu::SLdrDebugMenuDataMenu()
: mName(rstl::string_l("")) {}

SLdrDebugMenuDataMenu::~SLdrDebugMenuDataMenu() {}

ETypedefInterfaceType SLdrDebugMenuDataMenu::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x80d8f0d7); }

void SLdrDebugMenuDataMenu::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDebugMenuDataMenu::Clone() const {
  rstl::ncrc_ptr< SLdrDebugMenuDataMenu > copy = rstl::make_ncrc_ptr< SLdrDebugMenuDataMenu >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDebugMenuDataMenu::Load(SLdrDebugMenuDataMenu& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1b8dce65:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb02835ff:
      NScriptLoader::LoadTypedefs(to.mEntries, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebugMenuDataMenu::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb02835ff:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIDebugMenuData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDebugMenuDataMenu::DeepCopyTo(const SLdrDebugMenuDataMenu& from, SLdrDebugMenuDataMenu& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.mEntries, to.mEntries);
}

SLdrDebugMenuDataMenu SLdrDebugMenuDataMenu::MakeCopy(const SLdrDebugMenuDataMenu& from) {
  SLdrDebugMenuDataMenu copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDebugMenuDataMenu);
