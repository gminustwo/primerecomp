// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHeadTrackingSetup.hpp"

SLdrHeadTrackingSetup::SLdrHeadTrackingSetup()
: mHeadLocator(rstl::string_l(""))
, x18_(rstl::string_l(""))
, mBlendSpeed(8.0f)
, mHeightOffset(1.8f)
, mStillSpeed(2.0f)
, mStillTime(0.5f)
, mPoiSearchInterval(0.5f)
, x78_(2.0f)
, mEnabled(true)
, mTrackTarget(true)
, mLooksAway(false)
, mTrackPois(false) {}

SLdrHeadTrackingSetup::~SLdrHeadTrackingSetup() {}

void SLdrHeadTrackingSetup::Load(SLdrHeadTrackingSetup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdbd6a815:
      to.mHeadLocator = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc08c9c63:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3723badd:
      SLdrHeadTrackingConstraints::Load(to.mLimits, in, context);
      break;
    case 0x0f0f0a4e:
      SLdrHeadTrackingConstraints::Load(to.mLoseLimits, in, context);
      break;
    case 0xa59bafb6:
      SLdrHeadTrackingConstraints::Load(to.mRegainLimits, in, context);
      break;
    case 0xefef4b23:
      SLdrMinMaxDouble::Load(to.mLookAwayTime, in, context);
      break;
    case 0x9193b19e:
      SLdrMinMaxDouble::Load(to.mPoiDistance, in, context);
      break;
    case 0xc0da47bb:
      to.mBlendSpeed = in.ReadReal32();
      break;
    case 0xbd0524b0:
      to.mHeightOffset = in.ReadReal32();
      break;
    case 0xb8088acd:
      to.mStillSpeed = in.ReadReal32();
      break;
    case 0x42644486:
      to.mStillTime = in.ReadReal32();
      break;
    case 0xd7e866af:
      to.mPoiSearchInterval = in.ReadReal32();
      break;
    case 0xcdde3e4a:
      to.x78_ = in.ReadReal32();
      break;
    case 0xd7272d18:
      to.mEnabled = in.ReadBool();
      break;
    case 0x846098cd:
      to.mTrackTarget = in.ReadBool();
      break;
    case 0x7019afd6:
      to.mLooksAway = in.ReadBool();
      break;
    case 0xda397a04:
      to.mTrackPois = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHeadTrackingSetup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3723badd:
      size += SLdrHeadTrackingConstraints::CalculateAllocatedMemorySize(in);
      break;
    case 0x0f0f0a4e:
      size += SLdrHeadTrackingConstraints::CalculateAllocatedMemorySize(in);
      break;
    case 0xa59bafb6:
      size += SLdrHeadTrackingConstraints::CalculateAllocatedMemorySize(in);
      break;
    case 0xefef4b23:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x9193b19e:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrHeadTrackingSetup::DeepCopyTo(const SLdrHeadTrackingSetup& from, SLdrHeadTrackingSetup& to) {
  NScriptLoader::DeepCopy(from.mHeadLocator, to.mHeadLocator);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  SLdrHeadTrackingConstraints::DeepCopyTo(from.mLimits, to.mLimits);
  SLdrHeadTrackingConstraints::DeepCopyTo(from.mLoseLimits, to.mLoseLimits);
  SLdrHeadTrackingConstraints::DeepCopyTo(from.mRegainLimits, to.mRegainLimits);
  SLdrMinMaxDouble::DeepCopyTo(from.mLookAwayTime, to.mLookAwayTime);
  SLdrMinMaxDouble::DeepCopyTo(from.mPoiDistance, to.mPoiDistance);
  to.mBlendSpeed = from.mBlendSpeed;
  to.mHeightOffset = from.mHeightOffset;
  to.mStillSpeed = from.mStillSpeed;
  to.mStillTime = from.mStillTime;
  to.mPoiSearchInterval = from.mPoiSearchInterval;
  to.x78_ = from.x78_;
  to.mEnabled = from.mEnabled;
  to.mTrackTarget = from.mTrackTarget;
  to.mLooksAway = from.mLooksAway;
  to.mTrackPois = from.mTrackPois;
}

SLdrHeadTrackingSetup SLdrHeadTrackingSetup::MakeCopy(const SLdrHeadTrackingSetup& from) {
  SLdrHeadTrackingSetup copy;
  DeepCopyTo(from, copy);
  return copy;
}
