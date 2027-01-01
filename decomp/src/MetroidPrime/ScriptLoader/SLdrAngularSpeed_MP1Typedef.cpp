// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAngularSpeed_MP1Typedef.hpp"

SLdrAngularSpeed_MP1Typedef::SLdrAngularSpeed_MP1Typedef()
: mAnglePerSecond(1.2e+02f)
, mOverride(false) {}

SLdrAngularSpeed_MP1Typedef::~SLdrAngularSpeed_MP1Typedef() {}

void SLdrAngularSpeed_MP1Typedef::Load(SLdrAngularSpeed_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7e752b9f:
      to.mAnglePerSecond = in.ReadReal32();
      break;
    case 0x418c7e79:
      to.mOverride = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAngularSpeed_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAngularSpeed_MP1Typedef::DeepCopyTo(const SLdrAngularSpeed_MP1Typedef& from, SLdrAngularSpeed_MP1Typedef& to) {
  to.mAnglePerSecond = from.mAnglePerSecond;
  to.mOverride = from.mOverride;
}

SLdrAngularSpeed_MP1Typedef SLdrAngularSpeed_MP1Typedef::MakeCopy(const SLdrAngularSpeed_MP1Typedef& from) {
  SLdrAngularSpeed_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
