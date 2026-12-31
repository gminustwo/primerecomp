// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionWaypointFollower.hpp"

SLdrProjectileMotionWaypointFollower::SLdrProjectileMotionWaypointFollower()
: mSplineType(ELdrSplineType(0)) {}

SLdrProjectileMotionWaypointFollower::~SLdrProjectileMotionWaypointFollower() {}

ETypedefInterfaceType SLdrProjectileMotionWaypointFollower::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfd6de071); }

void SLdrProjectileMotionWaypointFollower::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionWaypointFollower::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionWaypointFollower > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionWaypointFollower >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionWaypointFollower::Load(SLdrProjectileMotionWaypointFollower& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeae9c7db:
      SLdrProjectileMotionCommonData::Load(to.mProjectileMotionCommonData, in, context);
      break;
    case 0xac9a023c:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x5574738f:
      to.mSplineType = LdrToEnum_SplineType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionWaypointFollower::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeae9c7db:
      size += SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0xac9a023c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionWaypointFollower::DeepCopyTo(const SLdrProjectileMotionWaypointFollower& from, SLdrProjectileMotionWaypointFollower& to) {
  SLdrProjectileMotionCommonData::DeepCopyTo(from.mProjectileMotionCommonData, to.mProjectileMotionCommonData);
  to.mSpline = from.mSpline;
  to.mSplineType = from.mSplineType;
}

SLdrProjectileMotionWaypointFollower SLdrProjectileMotionWaypointFollower::MakeCopy(const SLdrProjectileMotionWaypointFollower& from) {
  SLdrProjectileMotionWaypointFollower copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionWaypointFollower);
