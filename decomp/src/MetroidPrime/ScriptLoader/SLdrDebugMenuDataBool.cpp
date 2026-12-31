// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataBool.hpp"

SLdrDebugMenuDataBool::SLdrDebugMenuDataBool()
: mName(rstl::string_l(""))
, mDefault(false) {}

SLdrDebugMenuDataBool::~SLdrDebugMenuDataBool() {}

ETypedefInterfaceType SLdrDebugMenuDataBool::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x747f07e1); }

void SLdrDebugMenuDataBool::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDebugMenuDataBool::Clone() const {
  rstl::ncrc_ptr< SLdrDebugMenuDataBool > copy = rstl::make_ncrc_ptr< SLdrDebugMenuDataBool >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDebugMenuDataBool::Load(SLdrDebugMenuDataBool& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5abd598c:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xbb151f23:
      to.mDefault = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebugMenuDataBool::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDebugMenuDataBool::DeepCopyTo(const SLdrDebugMenuDataBool& from, SLdrDebugMenuDataBool& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  to.mDefault = from.mDefault;
}

SLdrDebugMenuDataBool SLdrDebugMenuDataBool::MakeCopy(const SLdrDebugMenuDataBool& from) {
  SLdrDebugMenuDataBool copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDebugMenuDataBool);
