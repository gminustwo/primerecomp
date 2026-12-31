// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBroadcastGlobalListener.hpp"

SLdrBroadcastGlobalListener::SLdrBroadcastGlobalListener()
: x8_(CDataEnumValue::Invalid()) {}

SLdrBroadcastGlobalListener::~SLdrBroadcastGlobalListener() {}

void SLdrBroadcastGlobalListener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBroadcastGlobalListener::Load(SLdrBroadcastGlobalListener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6de0dbdc:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBroadcastGlobalListener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBroadcastGlobalListener::DeepCopyTo(const SLdrBroadcastGlobalListener& from, SLdrBroadcastGlobalListener& to) {
  to.x8_ = from.x8_;
}

SLdrBroadcastGlobalListener SLdrBroadcastGlobalListener::MakeCopy(const SLdrBroadcastGlobalListener& from) {
  SLdrBroadcastGlobalListener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBroadcastGlobalListener);
