// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerActor.hpp"

SLdrPlayerActor::SLdrPlayerActor()
: x8_(true)
, x9_(true)
, xa_(false) {}

SLdrPlayerActor::~SLdrPlayerActor() {}

void SLdrPlayerActor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerActor::Load(SLdrPlayerActor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x75db43de:
      to.x8_ = in.ReadBool();
      break;
    case 0xd6fb8840:
      to.x9_ = in.ReadBool();
      break;
    case 0xc5cfd8ad:
      to.xa_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerActor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerActor::DeepCopyTo(const SLdrPlayerActor& from, SLdrPlayerActor& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
}

SLdrPlayerActor SLdrPlayerActor::MakeCopy(const SLdrPlayerActor& from) {
  SLdrPlayerActor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerActor);
