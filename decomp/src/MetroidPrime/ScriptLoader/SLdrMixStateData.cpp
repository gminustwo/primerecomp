// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMixStateData.hpp"

SLdrMixStateData::SLdrMixStateData()
: mMixStateType(ELdrMixStateType(1))
, mMusicFadeTimeUnitType(ELdrMusicFadeTimeUnitType(0))
, xc8_(0) {}

SLdrMixStateData::~SLdrMixStateData() {}

void SLdrMixStateData::Load(SLdrMixStateData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc274ec59:
      SLdrMusicTrackDataList::Load(to.mMusicTrackDataList, in, context);
      break;
    case 0xb317bb48:
      to.x50_.AssignFromStream(in, context.GetArena());
      break;
    case 0x15eaac59:
      to.x88_.AssignFromStream(in, context.GetArena());
      break;
    case 0x1335cef1:
      to.mMixStateType = LdrToEnum_MixStateType(in);
      break;
    case 0x57fcaf47:
      to.mMusicFadeTimeUnitType = LdrToEnum_MusicFadeTimeUnitType(in);
      break;
    case 0x67b89aa0:
      to.xc8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMixStateData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc274ec59:
      size += SLdrMusicTrackDataList::CalculateAllocatedMemorySize(in);
      break;
    case 0xb317bb48:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x15eaac59:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMixStateData::DeepCopyTo(const SLdrMixStateData& from, SLdrMixStateData& to) {
  SLdrMusicTrackDataList::DeepCopyTo(from.mMusicTrackDataList, to.mMusicTrackDataList);
  to.x50_ = from.x50_;
  to.x88_ = from.x88_;
  to.mMixStateType = from.mMixStateType;
  to.mMusicFadeTimeUnitType = from.mMusicFadeTimeUnitType;
  to.xc8_ = from.xc8_;
}

SLdrMixStateData SLdrMixStateData::MakeCopy(const SLdrMixStateData& from) {
  SLdrMixStateData copy;
  DeepCopyTo(from, copy);
  return copy;
}
