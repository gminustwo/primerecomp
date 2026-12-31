// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebugActorMP1.hpp"

SLdrDebugActorMP1::SLdrDebugActorMP1()
: x8_(CObjectId::Invalid()) {}

SLdrDebugActorMP1::~SLdrDebugActorMP1() {}

void SLdrDebugActorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDebugActorMP1::Load(SLdrDebugActorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa796c3fa:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebugActorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDebugActorMP1::DeepCopyTo(const SLdrDebugActorMP1& from, SLdrDebugActorMP1& to) {
  to.x8_ = from.x8_;
}

SLdrDebugActorMP1 SLdrDebugActorMP1::MakeCopy(const SLdrDebugActorMP1& from) {
  SLdrDebugActorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDebugActorMP1);
