// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLumaIntensity.hpp"

SLdrLumaIntensity::SLdrLumaIntensity()
: x0_(0.0f) {}

SLdrLumaIntensity::~SLdrLumaIntensity() {}

void SLdrLumaIntensity::Load(SLdrLumaIntensity& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdaf8bddf:
      to.x0_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLumaIntensity::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLumaIntensity::DeepCopyTo(const SLdrLumaIntensity& from, SLdrLumaIntensity& to) {
  to.x0_ = from.x0_;
}

SLdrLumaIntensity SLdrLumaIntensity::MakeCopy(const SLdrLumaIntensity& from) {
  SLdrLumaIntensity copy;
  DeepCopyTo(from, copy);
  return copy;
}
