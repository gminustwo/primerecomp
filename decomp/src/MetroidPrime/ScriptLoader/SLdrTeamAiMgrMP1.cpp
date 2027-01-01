// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTeamAiMgrMP1.hpp"

SLdrTeamAiMgrMP1::SLdrTeamAiMgrMP1()
: mAiCount(10)
, mMeleeCount(0)
, mProjectileCount(0)
, mUnknownCount(0)
, mMaxMeleeAttackerCount(0)
, mMaxProjectileAttackerCount(0)
, mPositionMode(0)
, mMeleeTimeInterval(0.0f)
, mProjectileTimeInterval(0.0f) {}

SLdrTeamAiMgrMP1::~SLdrTeamAiMgrMP1() {}

void SLdrTeamAiMgrMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTeamAiMgrMP1::Load(SLdrTeamAiMgrMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaf633369:
      to.mAiCount = in.ReadInt32();
      break;
    case 0x2b63f75d:
      to.mMeleeCount = in.ReadInt32();
      break;
    case 0x3cf87243:
      to.mProjectileCount = in.ReadInt32();
      break;
    case 0x6909bbc5:
      to.mUnknownCount = in.ReadInt32();
      break;
    case 0xa54fb1d9:
      to.mMaxMeleeAttackerCount = in.ReadInt32();
      break;
    case 0x74b28146:
      to.mMaxProjectileAttackerCount = in.ReadInt32();
      break;
    case 0xc4230367:
      to.mPositionMode = in.ReadInt32();
      break;
    case 0xc03234ab:
      to.mMeleeTimeInterval = in.ReadReal32();
      break;
    case 0x4dc66086:
      to.mProjectileTimeInterval = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTeamAiMgrMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTeamAiMgrMP1::DeepCopyTo(const SLdrTeamAiMgrMP1& from, SLdrTeamAiMgrMP1& to) {
  to.mAiCount = from.mAiCount;
  to.mMeleeCount = from.mMeleeCount;
  to.mProjectileCount = from.mProjectileCount;
  to.mUnknownCount = from.mUnknownCount;
  to.mMaxMeleeAttackerCount = from.mMaxMeleeAttackerCount;
  to.mMaxProjectileAttackerCount = from.mMaxProjectileAttackerCount;
  to.mPositionMode = from.mPositionMode;
  to.mMeleeTimeInterval = from.mMeleeTimeInterval;
  to.mProjectileTimeInterval = from.mProjectileTimeInterval;
}

SLdrTeamAiMgrMP1 SLdrTeamAiMgrMP1::MakeCopy(const SLdrTeamAiMgrMP1& from) {
  SLdrTeamAiMgrMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTeamAiMgrMP1);
