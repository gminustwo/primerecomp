// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataInt.hpp"

SLdrDebugMenuDataInt::SLdrDebugMenuDataInt()
: mName(rstl::string_l(""))
, mDefault(0)
, x4c_(0)
, x50_(0) {}

SLdrDebugMenuDataInt::~SLdrDebugMenuDataInt() {}

ETypedefInterfaceType SLdrDebugMenuDataInt::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2d75771c); }

void SLdrDebugMenuDataInt::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDebugMenuDataInt::Clone() const {
  rstl::ncrc_ptr< SLdrDebugMenuDataInt > copy = rstl::make_ncrc_ptr< SLdrDebugMenuDataInt >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDebugMenuDataInt::Load(SLdrDebugMenuDataInt& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x51aee2b3:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xae1a5588:
      NScriptLoader::LoadTexts(to.x20_, in, context);
      break;
    case 0x37fa7a0e:
      to.mDefault = in.ReadInt32();
      break;
    case 0xbcdfbcbc:
      to.x4c_ = in.ReadUint32();
      break;
    case 0x2fef1827:
      to.x50_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebugMenuDataInt::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae1a5588:
      NScriptLoader::AddListSize< rstl::string >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDebugMenuDataInt::DeepCopyTo(const SLdrDebugMenuDataInt& from, SLdrDebugMenuDataInt& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  to.mDefault = from.mDefault;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
}

SLdrDebugMenuDataInt SLdrDebugMenuDataInt::MakeCopy(const SLdrDebugMenuDataInt& from) {
  SLdrDebugMenuDataInt copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDebugMenuDataInt);
