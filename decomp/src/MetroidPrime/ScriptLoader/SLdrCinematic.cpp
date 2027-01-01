// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCinematic.hpp"

SLdrCinematic::SLdrCinematic()
: x8_(true)
, x9_(false) {}

SLdrCinematic::~SLdrCinematic() {}

void SLdrCinematic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCinematic::Load(SLdrCinematic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18d3b426:
      to.x8_ = in.ReadBool();
      break;
    case 0x9e67358a:
      to.x9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCinematic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCinematic::DeepCopyTo(const SLdrCinematic& from, SLdrCinematic& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
}

SLdrCinematic SLdrCinematic::MakeCopy(const SLdrCinematic& from) {
  SLdrCinematic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCinematic);
