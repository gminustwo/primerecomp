// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOrientationAxisFlags.hpp"

SLdrOrientationAxisFlags::SLdrOrientationAxisFlags()
: mX(false)
, mY(false)
, mZ(false) {}

SLdrOrientationAxisFlags::~SLdrOrientationAxisFlags() {}

void SLdrOrientationAxisFlags::Load(SLdrOrientationAxisFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe268748:
      to.mX = in.ReadBool();
      break;
    case 0xc01c3869:
      to.mY = in.ReadBool();
      break;
    case 0xf9f11d10:
      to.mZ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOrientationAxisFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrOrientationAxisFlags::DeepCopyTo(const SLdrOrientationAxisFlags& from, SLdrOrientationAxisFlags& to) {
  to.mX = from.mX;
  to.mY = from.mY;
  to.mZ = from.mZ;
}

SLdrOrientationAxisFlags SLdrOrientationAxisFlags::MakeCopy(const SLdrOrientationAxisFlags& from) {
  SLdrOrientationAxisFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
