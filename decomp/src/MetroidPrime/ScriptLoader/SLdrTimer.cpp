// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimer.hpp"

SLdrTimer::SLdrTimer()
: x8_(5.0f)
, xc_(0.0f)
, x10_(false)
, x11_(false)
, x12_(true) {}

SLdrTimer::~SLdrTimer() {}

void SLdrTimer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimer::Load(SLdrTimer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x651d6dfd:
      to.x8_ = in.ReadReal32();
      break;
    case 0x800e060e:
      to.xc_ = in.ReadReal32();
      break;
    case 0x72c7f9f4:
      to.x10_ = in.ReadBool();
      break;
    case 0x3459bf46:
      to.x11_ = in.ReadBool();
      break;
    case 0x77d0eae3:
      to.x12_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimer::DeepCopyTo(const SLdrTimer& from, SLdrTimer& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
  to.x12_ = from.x12_;
}

SLdrTimer SLdrTimer::MakeCopy(const SLdrTimer& from) {
  SLdrTimer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimer);
