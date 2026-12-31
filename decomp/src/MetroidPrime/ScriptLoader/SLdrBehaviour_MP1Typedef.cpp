// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBehaviour_MP1Typedef.hpp"

SLdrBehaviour_MP1Typedef::SLdrBehaviour_MP1Typedef()
: mBehavior(0) {}

SLdrBehaviour_MP1Typedef::~SLdrBehaviour_MP1Typedef() {}

void SLdrBehaviour_MP1Typedef::Load(SLdrBehaviour_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7c2341aa:
      to.mBehavior = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBehaviour_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBehaviour_MP1Typedef::DeepCopyTo(const SLdrBehaviour_MP1Typedef& from, SLdrBehaviour_MP1Typedef& to) {
  to.mBehavior = from.mBehavior;
}

SLdrBehaviour_MP1Typedef SLdrBehaviour_MP1Typedef::MakeCopy(const SLdrBehaviour_MP1Typedef& from) {
  SLdrBehaviour_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
