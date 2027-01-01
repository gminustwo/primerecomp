// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataProxy.hpp"

SLdrDebugMenuDataProxy::SLdrDebugMenuDataProxy()
: mName(rstl::string_l(""))
, x20_(rstl::string_l("")) {}

SLdrDebugMenuDataProxy::~SLdrDebugMenuDataProxy() {}

ETypedefInterfaceType SLdrDebugMenuDataProxy::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd6c19911); }

void SLdrDebugMenuDataProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDebugMenuDataProxy::Clone() const {
  rstl::ncrc_ptr< SLdrDebugMenuDataProxy > copy = rstl::make_ncrc_ptr< SLdrDebugMenuDataProxy >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDebugMenuDataProxy::Load(SLdrDebugMenuDataProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x44a797fb:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3c1dadd0:
      to.x20_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebugMenuDataProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDebugMenuDataProxy::DeepCopyTo(const SLdrDebugMenuDataProxy& from, SLdrDebugMenuDataProxy& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
}

SLdrDebugMenuDataProxy SLdrDebugMenuDataProxy::MakeCopy(const SLdrDebugMenuDataProxy& from) {
  SLdrDebugMenuDataProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDebugMenuDataProxy);
