// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPoiObject.hpp"

SLdrPoiObject::SLdrPoiObject()
: mPriority(3)
, mMaxDistance(2e+01f)
, mLookTime(4.0f)
, mIgnoreTime(12.0f)
, x80_(true)
, x81_(false)
, mHasOwnTimes(false) {}

SLdrPoiObject::~SLdrPoiObject() {}

void SLdrPoiObject::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPoiObject::Load(SLdrPoiObject& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x612bf70c:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0xf1068d46:
      to.mPriority = in.ReadInt32();
      break;
    case 0xfd270f30:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0xbcf6479d:
      to.mLookTime = in.ReadReal32();
      break;
    case 0x1f737211:
      to.mIgnoreTime = in.ReadReal32();
      break;
    case 0xeddb308d:
      to.x80_ = in.ReadBool();
      break;
    case 0xa183600c:
      to.x81_ = in.ReadBool();
      break;
    case 0x3c757a37:
      to.mHasOwnTimes = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPoiObject::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x612bf70c:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPoiObject::DeepCopyTo(const SLdrPoiObject& from, SLdrPoiObject& to) {
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  to.mPriority = from.mPriority;
  to.mMaxDistance = from.mMaxDistance;
  to.mLookTime = from.mLookTime;
  to.mIgnoreTime = from.mIgnoreTime;
  to.x80_ = from.x80_;
  to.x81_ = from.x81_;
  to.mHasOwnTimes = from.mHasOwnTimes;
}

SLdrPoiObject SLdrPoiObject::MakeCopy(const SLdrPoiObject& from) {
  SLdrPoiObject copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPoiObject);
