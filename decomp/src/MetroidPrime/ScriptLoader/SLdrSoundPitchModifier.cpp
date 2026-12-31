// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSoundPitchModifier.hpp"

SLdrSoundPitchModifier::SLdrSoundPitchModifier()
: x40_(false)
, x41_(false) {}

SLdrSoundPitchModifier::~SLdrSoundPitchModifier() {}

void SLdrSoundPitchModifier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSoundPitchModifier::Load(SLdrSoundPitchModifier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67b0fb4a:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x264d8fc4:
      to.x40_ = in.ReadBool();
      break;
    case 0x2cc1d702:
      to.x41_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSoundPitchModifier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67b0fb4a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSoundPitchModifier::DeepCopyTo(const SLdrSoundPitchModifier& from, SLdrSoundPitchModifier& to) {
  to.mSpline = from.mSpline;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
}

SLdrSoundPitchModifier SLdrSoundPitchModifier::MakeCopy(const SLdrSoundPitchModifier& from) {
  SLdrSoundPitchModifier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSoundPitchModifier);
