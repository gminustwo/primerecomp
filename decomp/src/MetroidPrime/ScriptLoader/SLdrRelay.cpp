// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelay.hpp"

SLdrRelay::SLdrRelay()
: x8_(false)
, x9_(false) {}

SLdrRelay::~SLdrRelay() {}

void SLdrRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelay::Load(SLdrRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf59484e6:
      to.x8_ = in.ReadBool();
      break;
    case 0x49d81978:
      to.x9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelay::DeepCopyTo(const SLdrRelay& from, SLdrRelay& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
}

SLdrRelay SLdrRelay::MakeCopy(const SLdrRelay& from) {
  SLdrRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelay);
