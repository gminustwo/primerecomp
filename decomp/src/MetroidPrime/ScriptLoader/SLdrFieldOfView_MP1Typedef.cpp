// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFieldOfView_MP1Typedef.hpp"

SLdrFieldOfView_MP1Typedef::SLdrFieldOfView_MP1Typedef()
: mFov(55.0f)
, mOverride(false) {}

SLdrFieldOfView_MP1Typedef::~SLdrFieldOfView_MP1Typedef() {}

void SLdrFieldOfView_MP1Typedef::Load(SLdrFieldOfView_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc28da821:
      to.mFov = in.ReadReal32();
      break;
    case 0xa69f273a:
      to.mOverride = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFieldOfView_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFieldOfView_MP1Typedef::DeepCopyTo(const SLdrFieldOfView_MP1Typedef& from, SLdrFieldOfView_MP1Typedef& to) {
  to.mFov = from.mFov;
  to.mOverride = from.mOverride;
}

SLdrFieldOfView_MP1Typedef SLdrFieldOfView_MP1Typedef::MakeCopy(const SLdrFieldOfView_MP1Typedef& from) {
  SLdrFieldOfView_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
