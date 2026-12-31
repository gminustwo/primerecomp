// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMixStateTransitionData.hpp"

SLdrMixStateTransitionData::SLdrMixStateTransitionData()
: mMixStateType(ELdrMixStateType(0))
, x74_(ELdrMusicFadeTimeUnitType(0))
, x78_(0)
, x7c_(ELdrMusicFadeTimeUnitType(0))
, x80_(ELdrMusicFadeTimeUnitType(0))
, x84_(false)
, x85_(false)
, x86_(false) {}

SLdrMixStateTransitionData::~SLdrMixStateTransitionData() {}

void SLdrMixStateTransitionData::Load(SLdrMixStateTransitionData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc8e1814:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x03a87689:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x8133794b:
      to.mMixStateType = LdrToEnum_MixStateType(in);
      break;
    case 0xcc6d5d52:
      to.x74_ = LdrToEnum_MusicFadeTimeUnitType(in);
      break;
    case 0x4e3216b4:
      to.x78_ = in.ReadUint32();
      break;
    case 0x0c3de911:
      to.x7c_ = LdrToEnum_MusicFadeTimeUnitType(in);
      break;
    case 0x22537ce3:
      to.x80_ = LdrToEnum_MusicFadeTimeUnitType(in);
      break;
    case 0x942afe6e:
      to.x84_ = in.ReadBool();
      break;
    case 0xfa7474b1:
      to.x85_ = in.ReadBool();
      break;
    case 0xa11dff95:
      to.x86_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMixStateTransitionData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc8e1814:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x03a87689:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMixStateTransitionData::DeepCopyTo(const SLdrMixStateTransitionData& from, SLdrMixStateTransitionData& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.mMixStateType = from.mMixStateType;
  to.x74_ = from.x74_;
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x85_ = from.x85_;
  to.x86_ = from.x86_;
}

SLdrMixStateTransitionData SLdrMixStateTransitionData::MakeCopy(const SLdrMixStateTransitionData& from) {
  SLdrMixStateTransitionData copy;
  DeepCopyTo(from, copy);
  return copy;
}
