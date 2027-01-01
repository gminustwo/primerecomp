// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuInt.hpp"

SLdrDynamicControlDebugMenuInt::SLdrDynamicControlDebugMenuInt()
: mName(rstl::string_l("Controller/Control Scheme/Example/Entry"))
, mValue(0)
, mAddToDebugMenu(false) {}

SLdrDynamicControlDebugMenuInt::~SLdrDynamicControlDebugMenuInt() {}

ETypedefInterfaceType SLdrDynamicControlDebugMenuInt::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0b3a8923); }

void SLdrDynamicControlDebugMenuInt::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlDebugMenuInt::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlDebugMenuInt > copy = rstl::make_ncrc_ptr< SLdrDynamicControlDebugMenuInt >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlDebugMenuInt::Load(SLdrDynamicControlDebugMenuInt& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa4b8b48c:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xbf2b235f:
      to.mMenuData = NScriptLoader::LoadTypedef< SLdrDebugMenuDataInt >(in, context);
      break;
    case 0x8e66985d:
      to.mWhenEqual = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xf9d778ab:
      to.mOtherwise = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x55f947cb:
      to.mValue = in.ReadInt32();
      break;
    case 0xe2a71c76:
      to.mAddToDebugMenu = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlDebugMenuInt::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbf2b235f:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x8e66985d:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xf9d778ab:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlDebugMenuInt::DeepCopyTo(const SLdrDynamicControlDebugMenuInt& from, SLdrDynamicControlDebugMenuInt& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.mMenuData, to.mMenuData);
  NScriptLoader::DeepCopy(from.mWhenEqual, to.mWhenEqual);
  NScriptLoader::DeepCopy(from.mOtherwise, to.mOtherwise);
  to.mValue = from.mValue;
  to.mAddToDebugMenu = from.mAddToDebugMenu;
}

SLdrDynamicControlDebugMenuInt SLdrDynamicControlDebugMenuInt::MakeCopy(const SLdrDynamicControlDebugMenuInt& from) {
  SLdrDynamicControlDebugMenuInt copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlDebugMenuInt);
