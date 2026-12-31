// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightIntensity.hpp"

SLdrLightIntensity::SLdrLightIntensity()
: x0_(3.1415927f) {}

SLdrLightIntensity::~SLdrLightIntensity() {}

void SLdrLightIntensity::Load(SLdrLightIntensity& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbdfc8a9e:
      to.x0_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightIntensity::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightIntensity::DeepCopyTo(const SLdrLightIntensity& from, SLdrLightIntensity& to) {
  to.x0_ = from.x0_;
}

SLdrLightIntensity SLdrLightIntensity::MakeCopy(const SLdrLightIntensity& from) {
  SLdrLightIntensity copy;
  DeepCopyTo(from, copy);
  return copy;
}
