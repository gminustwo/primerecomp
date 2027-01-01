// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSniperPoint.hpp"

SLdrSniperPoint::SLdrSniperPoint()
: x98_(5.0f)
, mMovementContext(ELdrMovementContext(0))
, xa0_(false)
, xa1_(false)
, xa2_(false) {}

SLdrSniperPoint::~SLdrSniperPoint() {}

void SLdrSniperPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSniperPoint::Load(SLdrSniperPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe7a1f7fa:
      SLdrAIPostCommonData::Load(to.mAIPostCommonData, in, context);
      break;
    case 0xc504e4fb:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0xc76350a3:
      to.x98_ = in.ReadReal32();
      break;
    case 0xe8a96a27:
      to.mMovementContext = LdrToEnum_MovementContext(in);
      break;
    case 0xe1cab31c:
      to.xa0_ = in.ReadBool();
      break;
    case 0xd62ad21b:
      to.xa1_ = in.ReadBool();
      break;
    case 0xfb1c0553:
      to.xa2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSniperPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe7a1f7fa:
      size += SLdrAIPostCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0xc504e4fb:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSniperPoint::DeepCopyTo(const SLdrSniperPoint& from, SLdrSniperPoint& to) {
  SLdrAIPostCommonData::DeepCopyTo(from.mAIPostCommonData, to.mAIPostCommonData);
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  to.x98_ = from.x98_;
  to.mMovementContext = from.mMovementContext;
  to.xa0_ = from.xa0_;
  to.xa1_ = from.xa1_;
  to.xa2_ = from.xa2_;
}

SLdrSniperPoint SLdrSniperPoint::MakeCopy(const SLdrSniperPoint& from) {
  SLdrSniperPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSniperPoint);
