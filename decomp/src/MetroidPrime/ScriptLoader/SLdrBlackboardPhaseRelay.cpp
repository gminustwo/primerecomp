// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBlackboardPhaseRelay.hpp"

SLdrBlackboardPhaseRelay::SLdrBlackboardPhaseRelay()
: x8_(CDataEnumValue::Invalid())
, xc_(0) {}

SLdrBlackboardPhaseRelay::~SLdrBlackboardPhaseRelay() {}

void SLdrBlackboardPhaseRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBlackboardPhaseRelay::Load(SLdrBlackboardPhaseRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfab4b0c9:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x61f60fd6:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBlackboardPhaseRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBlackboardPhaseRelay::DeepCopyTo(const SLdrBlackboardPhaseRelay& from, SLdrBlackboardPhaseRelay& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrBlackboardPhaseRelay SLdrBlackboardPhaseRelay::MakeCopy(const SLdrBlackboardPhaseRelay& from) {
  SLdrBlackboardPhaseRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBlackboardPhaseRelay);
