// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAiJumpPointMP1.hpp"

SLdrAiJumpPointMP1::SLdrAiJumpPointMP1()
: x8_(3.0f) {}

SLdrAiJumpPointMP1::~SLdrAiJumpPointMP1() {}

void SLdrAiJumpPointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAiJumpPointMP1::Load(SLdrAiJumpPointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae7dce91:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAiJumpPointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAiJumpPointMP1::DeepCopyTo(const SLdrAiJumpPointMP1& from, SLdrAiJumpPointMP1& to) {
  to.x8_ = from.x8_;
}

SLdrAiJumpPointMP1 SLdrAiJumpPointMP1::MakeCopy(const SLdrAiJumpPointMP1& from) {
  SLdrAiJumpPointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAiJumpPointMP1);
