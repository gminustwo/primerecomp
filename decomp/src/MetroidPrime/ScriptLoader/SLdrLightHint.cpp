// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightHint.hpp"

SLdrLightHint::SLdrLightHint()
: mLightHintType(ELdrLightHintType(0)) {}

SLdrLightHint::~SLdrLightHint() {}

void SLdrLightHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLightHint::Load(SLdrLightHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x512f3b2c:
      to.mLightHintType = LdrToEnum_LightHintType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightHint::DeepCopyTo(const SLdrLightHint& from, SLdrLightHint& to) {
  to.mLightHintType = from.mLightHintType;
}

SLdrLightHint SLdrLightHint::MakeCopy(const SLdrLightHint& from) {
  SLdrLightHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLightHint);
