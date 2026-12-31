// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorLineOfSight.hpp"

SLdrTargetSelectorLineOfSight::SLdrTargetSelectorLineOfSight()
: mOffset(CVector3f(0.0f, 2.0f, 0.0f))
, mJointName(rstl::string_l(""))
, mRange(4e+01f)
, mExtraRangeForTarget(0.0f)
, mCheckObstruction(true)
, mFromPlayer(false)
, mCheckRangeOnly(false)
, mBackward(false) {}

SLdrTargetSelectorLineOfSight::~SLdrTargetSelectorLineOfSight() {}

ETypedefInterfaceType SLdrTargetSelectorLineOfSight::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb9b839e4); }

void SLdrTargetSelectorLineOfSight::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorLineOfSight::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorLineOfSight > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorLineOfSight >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorLineOfSight::Load(SLdrTargetSelectorLineOfSight& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9c627e36:
      SLdrCollisionFilters::Load(to.mIncludeFilters, in, context);
      break;
    case 0x76bc690d:
      SLdrCollisionFilters::Load(to.mExcludeFilters, in, context);
      break;
    case 0xd47578ba:
      to.mOffset = CVector3f(in);
      break;
    case 0xfdf2d591:
      to.mJointName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xa4891ddc:
      to.mHalfWidth.AssignFromStream(in, context.GetArena());
      break;
    case 0x9c5adfa2:
      to.mHalfHeight.AssignFromStream(in, context.GetArena());
      break;
    case 0x2e1a5e07:
      SLdrTargetingFilters::Load(to.mTargetingFilters, in, context);
      break;
    case 0xc64ce054:
      to.mRange = in.ReadReal32();
      break;
    case 0x28d61cc4:
      to.mExtraRangeForTarget = in.ReadReal32();
      break;
    case 0x381608a7:
      to.mCheckObstruction = in.ReadBool();
      break;
    case 0x1e5cd0c7:
      to.mFromPlayer = in.ReadBool();
      break;
    case 0x2ab99339:
      to.mCheckRangeOnly = in.ReadBool();
      break;
    case 0xec1fb4b4:
      to.mBackward = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorLineOfSight::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9c627e36:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0x76bc690d:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xa4891ddc:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9c5adfa2:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x2e1a5e07:
      size += SLdrTargetingFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetSelectorLineOfSight::DeepCopyTo(const SLdrTargetSelectorLineOfSight& from, SLdrTargetSelectorLineOfSight& to) {
  SLdrCollisionFilters::DeepCopyTo(from.mIncludeFilters, to.mIncludeFilters);
  SLdrCollisionFilters::DeepCopyTo(from.mExcludeFilters, to.mExcludeFilters);
  to.mOffset = from.mOffset;
  NScriptLoader::DeepCopy(from.mJointName, to.mJointName);
  to.mHalfWidth = from.mHalfWidth;
  to.mHalfHeight = from.mHalfHeight;
  SLdrTargetingFilters::DeepCopyTo(from.mTargetingFilters, to.mTargetingFilters);
  to.mRange = from.mRange;
  to.mExtraRangeForTarget = from.mExtraRangeForTarget;
  to.mCheckObstruction = from.mCheckObstruction;
  to.mFromPlayer = from.mFromPlayer;
  to.mCheckRangeOnly = from.mCheckRangeOnly;
  to.mBackward = from.mBackward;
}

SLdrTargetSelectorLineOfSight SLdrTargetSelectorLineOfSight::MakeCopy(const SLdrTargetSelectorLineOfSight& from) {
  SLdrTargetSelectorLineOfSight copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorLineOfSight);
