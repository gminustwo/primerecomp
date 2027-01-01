// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMusicTrackDataList.hpp"

SLdrMusicTrackDataList::SLdrMusicTrackDataList()
: x0_(0)
, x4_(0)
, x8_(0)
, xc_(0)
, x10_(0)
, x14_(0)
, x18_(0)
, x1c_(0)
, x20_(0)
, x24_(0)
, x28_(0)
, x2c_(0)
, x30_(0)
, x34_(0)
, x38_(0)
, x3c_(0)
, x40_(0)
, x44_(0)
, x48_(0)
, x4c_(0) {}

SLdrMusicTrackDataList::~SLdrMusicTrackDataList() {}

void SLdrMusicTrackDataList::Load(SLdrMusicTrackDataList& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x10658967:
      to.x0_ = in.ReadUint32();
      break;
    case 0xf3d6f8b7:
      to.x4_ = in.ReadUint32();
      break;
    case 0xa6520203:
      to.x8_ = in.ReadUint32();
      break;
    case 0xbb28aeb2:
      to.xc_ = in.ReadUint32();
      break;
    case 0x1454ec9f:
      to.x10_ = in.ReadUint32();
      break;
    case 0x143fdad4:
      to.x14_ = in.ReadUint32();
      break;
    case 0x718f240f:
      to.x18_ = in.ReadUint32();
      break;
    case 0xc93a734b:
      to.x1c_ = in.ReadUint32();
      break;
    case 0x57d98cbc:
      to.x20_ = in.ReadUint32();
      break;
    case 0xad6956bd:
      to.x24_ = in.ReadUint32();
      break;
    case 0xa6509aa3:
      to.x28_ = in.ReadUint32();
      break;
    case 0xdea83362:
      to.x2c_ = in.ReadUint32();
      break;
    case 0x3a5ed3ae:
      to.x30_ = in.ReadUint32();
      break;
    case 0xf93a0bd6:
      to.x34_ = in.ReadUint32();
      break;
    case 0xd2fbeadd:
      to.x38_ = in.ReadUint32();
      break;
    case 0x2ab75b53:
      to.x3c_ = in.ReadUint32();
      break;
    case 0x998b36b2:
      to.x40_ = in.ReadUint32();
      break;
    case 0x47ec8436:
      to.x44_ = in.ReadUint32();
      break;
    case 0x07fbea71:
      to.x48_ = in.ReadUint32();
      break;
    case 0xd0a5f66c:
      to.x4c_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMusicTrackDataList::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMusicTrackDataList::DeepCopyTo(const SLdrMusicTrackDataList& from, SLdrMusicTrackDataList& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
}

SLdrMusicTrackDataList SLdrMusicTrackDataList::MakeCopy(const SLdrMusicTrackDataList& from) {
  SLdrMusicTrackDataList copy;
  DeepCopyTo(from, copy);
  return copy;
}
