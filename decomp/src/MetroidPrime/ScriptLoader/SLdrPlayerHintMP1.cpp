// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerHintMP1.hpp"

SLdrPlayerHintMP1::SLdrPlayerHintMP1()
: mPriority(10) {}

SLdrPlayerHintMP1::~SLdrPlayerHintMP1() {}

void SLdrPlayerHintMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerHintMP1::Load(SLdrPlayerHintMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3d78ae04:
      SLdrFlags7_MP1Typedef::Load(to.mOverrideFlags, in, context);
      break;
    case 0xe42819ab:
      to.mPriority = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerHintMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3d78ae04:
      size += SLdrFlags7_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerHintMP1::DeepCopyTo(const SLdrPlayerHintMP1& from, SLdrPlayerHintMP1& to) {
  SLdrFlags7_MP1Typedef::DeepCopyTo(from.mOverrideFlags, to.mOverrideFlags);
  to.mPriority = from.mPriority;
}

SLdrPlayerHintMP1 SLdrPlayerHintMP1::MakeCopy(const SLdrPlayerHintMP1& from) {
  SLdrPlayerHintMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerHintMP1);
