// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrToneTapHoldPair.hpp"

SLdrToneTapHoldPair::SLdrToneTapHoldPair()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid()) {}

SLdrToneTapHoldPair::~SLdrToneTapHoldPair() {}

void SLdrToneTapHoldPair::Load(SLdrToneTapHoldPair& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x245dd516:
      to.x0_ = CObjectId(in);
      break;
    case 0x2e1dbfe3:
      to.x10_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrToneTapHoldPair::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrToneTapHoldPair::DeepCopyTo(const SLdrToneTapHoldPair& from, SLdrToneTapHoldPair& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
}

SLdrToneTapHoldPair SLdrToneTapHoldPair::MakeCopy(const SLdrToneTapHoldPair& from) {
  SLdrToneTapHoldPair copy;
  DeepCopyTo(from, copy);
  return copy;
}
