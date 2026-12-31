// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositioning.hpp"

SLdrCreaturePositioning::SLdrCreaturePositioning()
: mArrivalDistance(1.0f)
, mMinTimeAtPosition(-1.0f)
, mRandomTimeAtPosition(0.0f)
, mCollisionRadius(1.0f)
, mMaxTimeWithoutValidPosition(2.0f)
, mIgnoreHeight(false) {}

SLdrCreaturePositioning::~SLdrCreaturePositioning() {}

void SLdrCreaturePositioning::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreaturePositioning::Load(SLdrCreaturePositioning& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01796c2e:
      NScriptLoader::LoadTypedefs(to.mPositionLogics, in, context);
      break;
    case 0x63b77db5:
      to.mArrivalDistance = in.ReadReal32();
      break;
    case 0x4f616624:
      to.mMinTimeAtPosition = in.ReadReal32();
      break;
    case 0x55598627:
      to.mRandomTimeAtPosition = in.ReadReal32();
      break;
    case 0xa4ebf419:
      to.mCollisionRadius = in.ReadReal32();
      break;
    case 0x39e86c18:
      to.mMaxTimeWithoutValidPosition = in.ReadReal32();
      break;
    case 0x9ce1c3c8:
      to.mIgnoreHeight = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositioning::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01796c2e:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreaturePositionLogic > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreaturePositioning::DeepCopyTo(const SLdrCreaturePositioning& from, SLdrCreaturePositioning& to) {
  NScriptLoader::DeepCopy(from.mPositionLogics, to.mPositionLogics);
  to.mArrivalDistance = from.mArrivalDistance;
  to.mMinTimeAtPosition = from.mMinTimeAtPosition;
  to.mRandomTimeAtPosition = from.mRandomTimeAtPosition;
  to.mCollisionRadius = from.mCollisionRadius;
  to.mMaxTimeWithoutValidPosition = from.mMaxTimeWithoutValidPosition;
  to.mIgnoreHeight = from.mIgnoreHeight;
}

SLdrCreaturePositioning SLdrCreaturePositioning::MakeCopy(const SLdrCreaturePositioning& from) {
  SLdrCreaturePositioning copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreaturePositioning);
