// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProxyPlayerMP1.hpp"

SLdrProxyPlayerMP1::SLdrProxyPlayerMP1() {}

SLdrProxyPlayerMP1::~SLdrProxyPlayerMP1() {}

void SLdrProxyPlayerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrProxyPlayerMP1::Load(SLdrProxyPlayerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrProxyPlayerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProxyPlayerMP1::DeepCopyTo(const SLdrProxyPlayerMP1& from, SLdrProxyPlayerMP1& to) {
}

SLdrProxyPlayerMP1 SLdrProxyPlayerMP1::MakeCopy(const SLdrProxyPlayerMP1& from) {
  SLdrProxyPlayerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrProxyPlayerMP1);
