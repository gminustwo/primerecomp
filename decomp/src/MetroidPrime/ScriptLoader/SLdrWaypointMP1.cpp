// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaypointMP1.hpp"

SLdrWaypointMP1::SLdrWaypointMP1()
: mSpeed(1.0f)
, mPause(0.0f)
, mPatternTranslate(0)
, mPatternOrient(0)
, mPatternFit(0)
, mBehavior(0)
, mBehaviorOrient(0)
, mBehaviorModifiers(0)
, mAnimation(0) {}

SLdrWaypointMP1::~SLdrWaypointMP1() {}

void SLdrWaypointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWaypointMP1::Load(SLdrWaypointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4dab4faa:
      to.mSpeed = in.ReadReal32();
      break;
    case 0x1939321b:
      to.mPause = in.ReadReal32();
      break;
    case 0x7d1d682f:
      to.mPatternTranslate = in.ReadInt32();
      break;
    case 0xc885796f:
      to.mPatternOrient = in.ReadInt32();
      break;
    case 0x2a680cb0:
      to.mPatternFit = in.ReadInt32();
      break;
    case 0x75b6ea84:
      to.mBehavior = in.ReadInt32();
      break;
    case 0xe66be857:
      to.mBehaviorOrient = in.ReadInt32();
      break;
    case 0x8906df9c:
      to.mBehaviorModifiers = in.ReadInt32();
      break;
    case 0x8d63f7f0:
      to.mAnimation = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaypointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaypointMP1::DeepCopyTo(const SLdrWaypointMP1& from, SLdrWaypointMP1& to) {
  to.mSpeed = from.mSpeed;
  to.mPause = from.mPause;
  to.mPatternTranslate = from.mPatternTranslate;
  to.mPatternOrient = from.mPatternOrient;
  to.mPatternFit = from.mPatternFit;
  to.mBehavior = from.mBehavior;
  to.mBehaviorOrient = from.mBehaviorOrient;
  to.mBehaviorModifiers = from.mBehaviorModifiers;
  to.mAnimation = from.mAnimation;
}

SLdrWaypointMP1 SLdrWaypointMP1::MakeCopy(const SLdrWaypointMP1& from) {
  SLdrWaypointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWaypointMP1);
