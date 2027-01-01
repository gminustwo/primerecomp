// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogVolumeFresnel.hpp"

SLdrFogVolumeFresnel::SLdrFogVolumeFresnel()
: x0_(45.0f)
, x4_(6e+01f)
, x8_(false) {}

SLdrFogVolumeFresnel::~SLdrFogVolumeFresnel() {}

void SLdrFogVolumeFresnel::Load(SLdrFogVolumeFresnel& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb55baee3:
      to.x0_ = in.ReadReal32();
      break;
    case 0x031259dd:
      to.x4_ = in.ReadReal32();
      break;
    case 0xd0742532:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogVolumeFresnel::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFogVolumeFresnel::DeepCopyTo(const SLdrFogVolumeFresnel& from, SLdrFogVolumeFresnel& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrFogVolumeFresnel SLdrFogVolumeFresnel::MakeCopy(const SLdrFogVolumeFresnel& from) {
  SLdrFogVolumeFresnel copy;
  DeepCopyTo(from, copy);
  return copy;
}
