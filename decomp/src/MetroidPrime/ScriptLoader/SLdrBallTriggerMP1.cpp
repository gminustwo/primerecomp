// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBallTriggerMP1.hpp"

SLdrBallTriggerMP1::SLdrBallTriggerMP1()
: mForce(2e+01f)
, mMinAngle(6e+01f)
, mMaxDistance(2e+01f)
, mStopPlayer(false)
, x21_(false) {}

SLdrBallTriggerMP1::~SLdrBallTriggerMP1() {}

void SLdrBallTriggerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBallTriggerMP1::Load(SLdrBallTriggerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe120909e:
      SLdrVector_MP1Typedef::Load(to.mForceAngle, in, context);
      break;
    case 0x7626f9da:
      to.mForce = in.ReadReal32();
      break;
    case 0x4a5844d3:
      to.mMinAngle = in.ReadReal32();
      break;
    case 0x704e3fe5:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0xf796974b:
      to.mStopPlayer = in.ReadBool();
      break;
    case 0x7eac941f:
      to.x21_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBallTriggerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe120909e:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBallTriggerMP1::DeepCopyTo(const SLdrBallTriggerMP1& from, SLdrBallTriggerMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mForceAngle, to.mForceAngle);
  to.mForce = from.mForce;
  to.mMinAngle = from.mMinAngle;
  to.mMaxDistance = from.mMaxDistance;
  to.mStopPlayer = from.mStopPlayer;
  to.x21_ = from.x21_;
}

SLdrBallTriggerMP1 SLdrBallTriggerMP1::MakeCopy(const SLdrBallTriggerMP1& from) {
  SLdrBallTriggerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBallTriggerMP1);
