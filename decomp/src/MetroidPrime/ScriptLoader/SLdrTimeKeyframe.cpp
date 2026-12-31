// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimeKeyframe.hpp"

SLdrTimeKeyframe::SLdrTimeKeyframe()
: x8_(0) {}

SLdrTimeKeyframe::~SLdrTimeKeyframe() {}

void SLdrTimeKeyframe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimeKeyframe::Load(SLdrTimeKeyframe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x68928b8b:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimeKeyframe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimeKeyframe::DeepCopyTo(const SLdrTimeKeyframe& from, SLdrTimeKeyframe& to) {
  to.x8_ = from.x8_;
}

SLdrTimeKeyframe SLdrTimeKeyframe::MakeCopy(const SLdrTimeKeyframe& from) {
  SLdrTimeKeyframe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimeKeyframe);
