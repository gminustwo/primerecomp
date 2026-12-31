// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTeamSizeTargetPriorityModifiers.hpp"

SLdrTeamSizeTargetPriorityModifiers::SLdrTeamSizeTargetPriorityModifiers()
: mUntargetedModifier(3e+01f)
, mBalanceModifier(15.0f)
, mMinTargeterDifference(2)
, mMaxTargeters(999)
, mPriorityModifier(0.0f)
, mPreferUntargeted(true)
, mBalanceTargeters(true) {}

SLdrTeamSizeTargetPriorityModifiers::~SLdrTeamSizeTargetPriorityModifiers() {}

void SLdrTeamSizeTargetPriorityModifiers::Load(SLdrTeamSizeTargetPriorityModifiers& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x63219093:
      to.mUntargetedModifier = in.ReadReal32();
      break;
    case 0x6988d1b4:
      to.mBalanceModifier = in.ReadReal32();
      break;
    case 0xc93ab53b:
      to.mMinTargeterDifference = in.ReadInt32();
      break;
    case 0x1ae25cf2:
      to.mMaxTargeters = in.ReadInt32();
      break;
    case 0x75af2f5d:
      to.mPriorityModifier = in.ReadReal32();
      break;
    case 0xbbd9e4a8:
      to.mPreferUntargeted = in.ReadBool();
      break;
    case 0x00c90d3c:
      to.mBalanceTargeters = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTeamSizeTargetPriorityModifiers::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTeamSizeTargetPriorityModifiers::DeepCopyTo(const SLdrTeamSizeTargetPriorityModifiers& from, SLdrTeamSizeTargetPriorityModifiers& to) {
  to.mUntargetedModifier = from.mUntargetedModifier;
  to.mBalanceModifier = from.mBalanceModifier;
  to.mMinTargeterDifference = from.mMinTargeterDifference;
  to.mMaxTargeters = from.mMaxTargeters;
  to.mPriorityModifier = from.mPriorityModifier;
  to.mPreferUntargeted = from.mPreferUntargeted;
  to.mBalanceTargeters = from.mBalanceTargeters;
}

SLdrTeamSizeTargetPriorityModifiers SLdrTeamSizeTargetPriorityModifiers::MakeCopy(const SLdrTeamSizeTargetPriorityModifiers& from) {
  SLdrTeamSizeTargetPriorityModifiers copy;
  DeepCopyTo(from, copy);
  return copy;
}
