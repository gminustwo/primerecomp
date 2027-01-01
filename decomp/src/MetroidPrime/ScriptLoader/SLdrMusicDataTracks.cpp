// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMusicDataTracks.hpp"

SLdrMusicDataTracks::SLdrMusicDataTracks()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(CObjectId::Invalid())
, x50_(CObjectId::Invalid())
, x60_(CObjectId::Invalid())
, x70_(CObjectId::Invalid())
, x80_(CObjectId::Invalid())
, x90_(CObjectId::Invalid())
, xa0_(CObjectId::Invalid())
, xb0_(CObjectId::Invalid())
, xc0_(CObjectId::Invalid())
, xd0_(CObjectId::Invalid())
, xe0_(CObjectId::Invalid())
, xf0_(CObjectId::Invalid())
, x100_(CObjectId::Invalid())
, x110_(CObjectId::Invalid())
, x120_(CObjectId::Invalid())
, x130_(CObjectId::Invalid())
, mMusicDataRetronomeTrack(ELdrMusicDataRetronomeTrack(0)) {}

SLdrMusicDataTracks::~SLdrMusicDataTracks() {}

void SLdrMusicDataTracks::Load(SLdrMusicDataTracks& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd3e1ba51:
      to.x0_ = CObjectId(in);
      break;
    case 0x577c42ec:
      to.x10_ = CObjectId(in);
      break;
    case 0xed5bcc7e:
      to.x20_ = CObjectId(in);
      break;
    case 0x663ac3ea:
      to.x30_ = CObjectId(in);
      break;
    case 0x31944ab4:
      to.x40_ = CObjectId(in);
      break;
    case 0x35d0a6ce:
      to.x50_ = CObjectId(in);
      break;
    case 0xaab7ba5f:
      to.x60_ = CObjectId(in);
      break;
    case 0x33a62237:
      to.x70_ = CObjectId(in);
      break;
    case 0x71b5953b:
      to.x80_ = CObjectId(in);
      break;
    case 0x9640da3c:
      to.x90_ = CObjectId(in);
      break;
    case 0x67c7fb63:
      to.xa0_ = CObjectId(in);
      break;
    case 0xec194947:
      to.xb0_ = CObjectId(in);
      break;
    case 0xb1eb63a9:
      to.xc0_ = CObjectId(in);
      break;
    case 0xb24ebbf4:
      to.xd0_ = CObjectId(in);
      break;
    case 0xccda4a9c:
      to.xe0_ = CObjectId(in);
      break;
    case 0xb325de46:
      to.xf0_ = CObjectId(in);
      break;
    case 0x1eb3359d:
      to.x100_ = CObjectId(in);
      break;
    case 0x7fcd5bde:
      to.x110_ = CObjectId(in);
      break;
    case 0x108967bb:
      to.x120_ = CObjectId(in);
      break;
    case 0xe6892b6c:
      to.x130_ = CObjectId(in);
      break;
    case 0x32d6d5d3:
      to.mMusicDataRetronomeTrack = LdrToEnum_MusicDataRetronomeTrack(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMusicDataTracks::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMusicDataTracks::DeepCopyTo(const SLdrMusicDataTracks& from, SLdrMusicDataTracks& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x60_ = from.x60_;
  to.x70_ = from.x70_;
  to.x80_ = from.x80_;
  to.x90_ = from.x90_;
  to.xa0_ = from.xa0_;
  to.xb0_ = from.xb0_;
  to.xc0_ = from.xc0_;
  to.xd0_ = from.xd0_;
  to.xe0_ = from.xe0_;
  to.xf0_ = from.xf0_;
  to.x100_ = from.x100_;
  to.x110_ = from.x110_;
  to.x120_ = from.x120_;
  to.x130_ = from.x130_;
  to.mMusicDataRetronomeTrack = from.mMusicDataRetronomeTrack;
}

SLdrMusicDataTracks SLdrMusicDataTracks::MakeCopy(const SLdrMusicDataTracks& from) {
  SLdrMusicDataTracks copy;
  DeepCopyTo(from, copy);
  return copy;
}
