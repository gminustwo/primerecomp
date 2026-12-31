// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimerProgression.hpp"

SLdrTimerProgression::SLdrTimerProgression()
: mDuration(5.0f)
, xc_(0)
, x10_(false)
, x11_(false) {}

SLdrTimerProgression::~SLdrTimerProgression() {}

void SLdrTimerProgression::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimerProgression::Load(SLdrTimerProgression& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3cbaf7a1:
      to.mDuration = in.ReadReal32();
      break;
    case 0x17e82fc8:
      to.xc_ = in.ReadUint32();
      break;
    case 0x64625569:
      to.x10_ = in.ReadBool();
      break;
    case 0xe3a88d27:
      to.x11_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimerProgression::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimerProgression::DeepCopyTo(const SLdrTimerProgression& from, SLdrTimerProgression& to) {
  to.mDuration = from.mDuration;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
}

SLdrTimerProgression SLdrTimerProgression::MakeCopy(const SLdrTimerProgression& from) {
  SLdrTimerProgression copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimerProgression);
