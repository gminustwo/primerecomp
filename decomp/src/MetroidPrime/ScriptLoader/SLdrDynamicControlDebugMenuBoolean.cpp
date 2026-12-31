// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuBoolean.hpp"

SLdrDynamicControlDebugMenuBoolean::SLdrDynamicControlDebugMenuBoolean()
: mName(rstl::string_l("Controller/Control Scheme/Example/Entry"))
, mAddToDebugMenu(false)
, mDefault(false)
, mValue(true) {}

SLdrDynamicControlDebugMenuBoolean::~SLdrDynamicControlDebugMenuBoolean() {}

ETypedefInterfaceType SLdrDynamicControlDebugMenuBoolean::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7b0693be); }

void SLdrDynamicControlDebugMenuBoolean::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlDebugMenuBoolean::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlDebugMenuBoolean > copy = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuBoolean >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlDebugMenuBoolean::Load(SLdrDynamicControlDebugMenuBoolean& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xec992db9:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe31f88a1:
      to.mWhenEqual = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x266d3980:
      to.mOtherwise = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x8748ad45:
      to.mAddToDebugMenu = in.ReadBool();
      break;
    case 0xdda65290:
      to.mDefault = in.ReadBool();
      break;
    case 0xbca34c78:
      to.mValue = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlDebugMenuBoolean::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe31f88a1:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x266d3980:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlDebugMenuBoolean::DeepCopyTo(const SLdrDynamicControlDebugMenuBoolean& from, SLdrDynamicControlDebugMenuBoolean& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.mWhenEqual, to.mWhenEqual);
  NScriptLoader::DeepCopy(from.mOtherwise, to.mOtherwise);
  to.mAddToDebugMenu = from.mAddToDebugMenu;
  to.mDefault = from.mDefault;
  to.mValue = from.mValue;
}

SLdrDynamicControlDebugMenuBoolean SLdrDynamicControlDebugMenuBoolean::MakeCopy(const SLdrDynamicControlDebugMenuBoolean& from) {
  SLdrDynamicControlDebugMenuBoolean copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlDebugMenuBoolean);
