// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBroadcastGlobal.hpp"

SLdrBroadcastGlobal::SLdrBroadcastGlobal()
: x8_(CDataEnumValue::Invalid()) {}

SLdrBroadcastGlobal::~SLdrBroadcastGlobal() {}

void SLdrBroadcastGlobal::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBroadcastGlobal::Load(SLdrBroadcastGlobal& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd8119c76:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBroadcastGlobal::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBroadcastGlobal::DeepCopyTo(const SLdrBroadcastGlobal& from, SLdrBroadcastGlobal& to) {
  to.x8_ = from.x8_;
}

SLdrBroadcastGlobal SLdrBroadcastGlobal::MakeCopy(const SLdrBroadcastGlobal& from) {
  SLdrBroadcastGlobal copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBroadcastGlobal);
