// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCoverPoint.hpp"

SLdrCoverPoint::SLdrCoverPoint()
: mCoverType(ELdrCoverType(1))
, mOnlyForFactions(false) {}

SLdrCoverPoint::~SLdrCoverPoint() {}

void SLdrCoverPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCoverPoint::Load(SLdrCoverPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb49041c3:
      SLdrAIPostCommonData::Load(to.mAIPostCommonData, in, context);
      break;
    case 0xa9d3c829:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0x91f87ee2:
      to.mCoverType = LdrToEnum_CoverType(in);
      break;
    case 0x39805ebf:
      to.mOnlyForFactions = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCoverPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb49041c3:
      size += SLdrAIPostCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0xa9d3c829:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCoverPoint::DeepCopyTo(const SLdrCoverPoint& from, SLdrCoverPoint& to) {
  SLdrAIPostCommonData::DeepCopyTo(from.mAIPostCommonData, to.mAIPostCommonData);
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  to.mCoverType = from.mCoverType;
  to.mOnlyForFactions = from.mOnlyForFactions;
}

SLdrCoverPoint SLdrCoverPoint::MakeCopy(const SLdrCoverPoint& from) {
  SLdrCoverPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCoverPoint);
