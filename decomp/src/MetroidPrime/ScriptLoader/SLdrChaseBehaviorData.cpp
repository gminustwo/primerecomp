// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChaseBehaviorData.hpp"

SLdrChaseBehaviorData::SLdrChaseBehaviorData()
: mHeight(0.0f)
, mCombatHeight(0.0f)
, mDistance(0.0f)
, mCombatDistance(0.0f)
, mExtraCombatDistance(0.0f)
, mMaxDistance(1e+02f)
, mRunAngle(1.5e+02f)
, mRunRate(2.0f)
, mRunDelay(0.5f)
, mMinHeadingAngle(0.1f) {}

SLdrChaseBehaviorData::~SLdrChaseBehaviorData() {}

ETypedefInterfaceType SLdrChaseBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8836830b); }

void SLdrChaseBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrChaseBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrChaseBehaviorData > copy = rstl::make_ncrc_ptr< SLdrChaseBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrChaseBehaviorData::Load(SLdrChaseBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x07e50de1:
      to.mDistanceSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x2c7d7010:
      SLdrConvergence::Load(to.mHeightConvergence, in, context);
      break;
    case 0xf4e1cd12:
      SLdrConvergence::Load(to.mDesiredDistanceConvergence, in, context);
      break;
    case 0xc18ed056:
      SLdrConvergence::Load(to.mDistanceConvergence, in, context);
      break;
    case 0x293c7c0b:
      SLdrConvergence::Load(to.mHeadingConvergence, in, context);
      break;
    case 0x2e87022d:
      to.mHeadingSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xebafa8dc:
      to.mHeadingAngleSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x12e4ee9c:
      to.mHeadingTurnSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x2c5c213f:
      to.mHeight = in.ReadReal32();
      break;
    case 0x084dfe58:
      to.mCombatHeight = in.ReadReal32();
      break;
    case 0x70a2960f:
      to.mDistance = in.ReadReal32();
      break;
    case 0x3c85e8a6:
      to.mCombatDistance = in.ReadReal32();
      break;
    case 0x6cb98cc4:
      to.mExtraCombatDistance = in.ReadReal32();
      break;
    case 0x09cc14ab:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0x189b0622:
      to.mRunAngle = in.ReadReal32();
      break;
    case 0x6aa1a5b7:
      to.mRunRate = in.ReadReal32();
      break;
    case 0x31c278df:
      to.mRunDelay = in.ReadReal32();
      break;
    case 0xf8c467fb:
      to.mMinHeadingAngle = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChaseBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x07e50de1:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x2c7d7010:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xf4e1cd12:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xc18ed056:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x293c7c0b:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x2e87022d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xebafa8dc:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x12e4ee9c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrChaseBehaviorData::DeepCopyTo(const SLdrChaseBehaviorData& from, SLdrChaseBehaviorData& to) {
  to.mDistanceSpline = from.mDistanceSpline;
  SLdrConvergence::DeepCopyTo(from.mHeightConvergence, to.mHeightConvergence);
  SLdrConvergence::DeepCopyTo(from.mDesiredDistanceConvergence, to.mDesiredDistanceConvergence);
  SLdrConvergence::DeepCopyTo(from.mDistanceConvergence, to.mDistanceConvergence);
  SLdrConvergence::DeepCopyTo(from.mHeadingConvergence, to.mHeadingConvergence);
  to.mHeadingSpeedSpline = from.mHeadingSpeedSpline;
  to.mHeadingAngleSpline = from.mHeadingAngleSpline;
  to.mHeadingTurnSpline = from.mHeadingTurnSpline;
  to.mHeight = from.mHeight;
  to.mCombatHeight = from.mCombatHeight;
  to.mDistance = from.mDistance;
  to.mCombatDistance = from.mCombatDistance;
  to.mExtraCombatDistance = from.mExtraCombatDistance;
  to.mMaxDistance = from.mMaxDistance;
  to.mRunAngle = from.mRunAngle;
  to.mRunRate = from.mRunRate;
  to.mRunDelay = from.mRunDelay;
  to.mMinHeadingAngle = from.mMinHeadingAngle;
}

SLdrChaseBehaviorData SLdrChaseBehaviorData::MakeCopy(const SLdrChaseBehaviorData& from) {
  SLdrChaseBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrChaseBehaviorData);
