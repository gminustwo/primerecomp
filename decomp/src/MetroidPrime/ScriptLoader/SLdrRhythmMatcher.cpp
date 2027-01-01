// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRhythmMatcher.hpp"

SLdrRhythmMatcher::SLdrRhythmMatcher()
: mRetronomePulseType(ELdrRetronomePulseType(0))
, x44_(0)
, x48_(0)
, mMusicDataRetronomeTrack(ELdrMusicDataRetronomeTrack(0)) {}

SLdrRhythmMatcher::~SLdrRhythmMatcher() {}

void SLdrRhythmMatcher::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRhythmMatcher::Load(SLdrRhythmMatcher& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4fb9dbf6:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x1827f0c2:
      to.mRetronomePulseType = LdrToEnum_RetronomePulseType(in);
      break;
    case 0xaee5f569:
      to.x44_ = in.ReadUint32();
      break;
    case 0x9dee80af:
      to.x48_ = in.ReadUint32();
      break;
    case 0x6473a6c9:
      to.mMusicDataRetronomeTrack = LdrToEnum_MusicDataRetronomeTrack(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRhythmMatcher::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4fb9dbf6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRhythmMatcher::DeepCopyTo(const SLdrRhythmMatcher& from, SLdrRhythmMatcher& to) {
  to.mSpline = from.mSpline;
  to.mRetronomePulseType = from.mRetronomePulseType;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.mMusicDataRetronomeTrack = from.mMusicDataRetronomeTrack;
}

SLdrRhythmMatcher SLdrRhythmMatcher::MakeCopy(const SLdrRhythmMatcher& from) {
  SLdrRhythmMatcher copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRhythmMatcher);
