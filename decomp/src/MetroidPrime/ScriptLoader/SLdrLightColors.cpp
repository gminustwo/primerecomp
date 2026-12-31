// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightColors.hpp"

SLdrLightColors::SLdrLightColors()
: x0_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f)) {}

SLdrLightColors::~SLdrLightColors() {}

void SLdrLightColors::Load(SLdrLightColors& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8f421907:
      to.x0_ = CColor4f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightColors::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightColors::DeepCopyTo(const SLdrLightColors& from, SLdrLightColors& to) {
  to.x0_ = from.x0_;
}

SLdrLightColors SLdrLightColors::MakeCopy(const SLdrLightColors& from) {
  SLdrLightColors copy;
  DeepCopyTo(from, copy);
  return copy;
}
