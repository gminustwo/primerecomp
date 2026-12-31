// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOrbitLockOn.hpp"

SLdrOrbitLockOn::SLdrOrbitLockOn()
: x0_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x48_(true) {}

SLdrOrbitLockOn::~SLdrOrbitLockOn() {}

void SLdrOrbitLockOn::Load(SLdrOrbitLockOn& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa0554c46:
      to.x0_ = CColor4f(in);
      break;
    case 0x465eb889:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x73b0c0fd:
      to.x48_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOrbitLockOn::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x465eb889:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOrbitLockOn::DeepCopyTo(const SLdrOrbitLockOn& from, SLdrOrbitLockOn& to) {
  to.x0_ = from.x0_;
  to.mSpline = from.mSpline;
  to.x48_ = from.x48_;
}

SLdrOrbitLockOn SLdrOrbitLockOn::MakeCopy(const SLdrOrbitLockOn& from) {
  SLdrOrbitLockOn copy;
  DeepCopyTo(from, copy);
  return copy;
}
