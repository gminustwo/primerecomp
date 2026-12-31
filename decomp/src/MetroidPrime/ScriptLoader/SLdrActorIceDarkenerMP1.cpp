// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorIceDarkenerMP1.hpp"

SLdrActorIceDarkenerMP1::SLdrActorIceDarkenerMP1()
: x8_(1.0f)
, xc_(true) {}

SLdrActorIceDarkenerMP1::~SLdrActorIceDarkenerMP1() {}

void SLdrActorIceDarkenerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorIceDarkenerMP1::Load(SLdrActorIceDarkenerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x160e1c00:
      to.x8_ = in.ReadReal32();
      break;
    case 0x35a2afcb:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorIceDarkenerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorIceDarkenerMP1::DeepCopyTo(const SLdrActorIceDarkenerMP1& from, SLdrActorIceDarkenerMP1& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrActorIceDarkenerMP1 SLdrActorIceDarkenerMP1::MakeCopy(const SLdrActorIceDarkenerMP1& from) {
  SLdrActorIceDarkenerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorIceDarkenerMP1);
