// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRetronome.hpp"

SLdrRetronome::SLdrRetronome()
: x8_(0.0f)
, mMusicDataRetronomeTrack(ELdrMusicDataRetronomeTrack(0))
, x10_(true)
, x11_(false)
, x12_(false)
, x13_(false) {}

SLdrRetronome::~SLdrRetronome() {}

void SLdrRetronome::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRetronome::Load(SLdrRetronome& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x63162a7b:
      to.x8_ = in.ReadReal32();
      break;
    case 0x622eb60d:
      to.mMusicDataRetronomeTrack = LdrToEnum_MusicDataRetronomeTrack(in);
      break;
    case 0x5aa73f8c:
      to.x10_ = in.ReadBool();
      break;
    case 0x8c75c29e:
      to.x11_ = in.ReadBool();
      break;
    case 0x8802e5c5:
      to.x12_ = in.ReadBool();
      break;
    case 0xb574f8ce:
      to.x13_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRetronome::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRetronome::DeepCopyTo(const SLdrRetronome& from, SLdrRetronome& to) {
  to.x8_ = from.x8_;
  to.mMusicDataRetronomeTrack = from.mMusicDataRetronomeTrack;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
  to.x12_ = from.x12_;
  to.x13_ = from.x13_;
}

SLdrRetronome SLdrRetronome::MakeCopy(const SLdrRetronome& from) {
  SLdrRetronome copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRetronome);
