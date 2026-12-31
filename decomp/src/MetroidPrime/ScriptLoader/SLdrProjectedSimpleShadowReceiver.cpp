// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectedSimpleShadowReceiver.hpp"

SLdrProjectedSimpleShadowReceiver::SLdrProjectedSimpleShadowReceiver()
: x8_(CObjectId::Invalid())
, x1c_(false) {}

SLdrProjectedSimpleShadowReceiver::~SLdrProjectedSimpleShadowReceiver() {}

void SLdrProjectedSimpleShadowReceiver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrProjectedSimpleShadowReceiver::Load(SLdrProjectedSimpleShadowReceiver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4b9f03c7:
      to.x8_ = CObjectId(in);
      break;
    case 0xd371b0c2:
      SLdrDepthBiasOverride::Load(to.mDepthBiasOverride, in, context);
      break;
    case 0xaaafaee5:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectedSimpleShadowReceiver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd371b0c2:
      size += SLdrDepthBiasOverride::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectedSimpleShadowReceiver::DeepCopyTo(const SLdrProjectedSimpleShadowReceiver& from, SLdrProjectedSimpleShadowReceiver& to) {
  to.x8_ = from.x8_;
  SLdrDepthBiasOverride::DeepCopyTo(from.mDepthBiasOverride, to.mDepthBiasOverride);
  to.x1c_ = from.x1c_;
}

SLdrProjectedSimpleShadowReceiver SLdrProjectedSimpleShadowReceiver::MakeCopy(const SLdrProjectedSimpleShadowReceiver& from) {
  SLdrProjectedSimpleShadowReceiver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrProjectedSimpleShadowReceiver);
