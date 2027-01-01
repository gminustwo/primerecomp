// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureCoverCombatBehavior.hpp"

SLdrCreatureCoverCombatBehavior::SLdrCreatureCoverCombatBehavior()
: mFiringOffset(CVector3f(0.0f, 1.72f, 1.75f))
, mSearchRadius(5e+01f)
, mMinTargetDistance(6.0f)
, mTurnThreshold(2e+01f)
, mDirectionalTurnThreshold(3e+01f)
, mMaxTargetAngle(9e+01f)
, mMaxTargetDistance(5e+01f)
, mDirectionalDistance(15.0f)
, mPathObstructionRadius(1.0f)
, mStartsEnabled(true)
, mAbandonWhenExposed(true)
, mIgnoreCoverLimits(false) {}

SLdrCreatureCoverCombatBehavior::~SLdrCreatureCoverCombatBehavior() {}

void SLdrCreatureCoverCombatBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureCoverCombatBehavior::Load(SLdrCreatureCoverCombatBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x823e54f4:
      NScriptLoader::LoadTypedefs(to.mActions, in, context);
      break;
    case 0x7118d2db:
      to.mActionSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x26c37c5c:
      to.mFiringOffset = CVector3f(in);
      break;
    case 0xde1ad3db:
      NScriptLoader::LoadTypedefs(to.mCoverPointConditions, in, context);
      break;
    case 0xbe36f496:
      to.mSearchRadius = in.ReadReal32();
      break;
    case 0x6e2a2cb8:
      to.mMinTargetDistance = in.ReadReal32();
      break;
    case 0xcac473a4:
      to.mTurnThreshold = in.ReadReal32();
      break;
    case 0x050cc969:
      to.mDirectionalTurnThreshold = in.ReadReal32();
      break;
    case 0xe8ae1224:
      to.mMaxTargetAngle = in.ReadReal32();
      break;
    case 0xae78c1c6:
      to.mMaxTargetDistance = in.ReadReal32();
      break;
    case 0xd2e12957:
      to.mDirectionalDistance = in.ReadReal32();
      break;
    case 0x5c96dac2:
      to.mPathObstructionRadius = in.ReadReal32();
      break;
    case 0xc7baeefa:
      to.mStartsEnabled = in.ReadBool();
      break;
    case 0x41a369fe:
      to.mAbandonWhenExposed = in.ReadBool();
      break;
    case 0x8f9b662d:
      to.mIgnoreCoverLimits = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureCoverCombatBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x823e54f4:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x7118d2db:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xde1ad3db:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureCoverCombatBehavior::DeepCopyTo(const SLdrCreatureCoverCombatBehavior& from, SLdrCreatureCoverCombatBehavior& to) {
  NScriptLoader::DeepCopy(from.mActions, to.mActions);
  NScriptLoader::DeepCopy(from.mActionSelector, to.mActionSelector);
  to.mFiringOffset = from.mFiringOffset;
  NScriptLoader::DeepCopy(from.mCoverPointConditions, to.mCoverPointConditions);
  to.mSearchRadius = from.mSearchRadius;
  to.mMinTargetDistance = from.mMinTargetDistance;
  to.mTurnThreshold = from.mTurnThreshold;
  to.mDirectionalTurnThreshold = from.mDirectionalTurnThreshold;
  to.mMaxTargetAngle = from.mMaxTargetAngle;
  to.mMaxTargetDistance = from.mMaxTargetDistance;
  to.mDirectionalDistance = from.mDirectionalDistance;
  to.mPathObstructionRadius = from.mPathObstructionRadius;
  to.mStartsEnabled = from.mStartsEnabled;
  to.mAbandonWhenExposed = from.mAbandonWhenExposed;
  to.mIgnoreCoverLimits = from.mIgnoreCoverLimits;
}

SLdrCreatureCoverCombatBehavior SLdrCreatureCoverCombatBehavior::MakeCopy(const SLdrCreatureCoverCombatBehavior& from) {
  SLdrCreatureCoverCombatBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureCoverCombatBehavior);
