// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionUnobstructedPath.hpp"

SLdrCreatureConditionUnobstructedPath::SLdrCreatureConditionUnobstructedPath()
: mDirection(CVector3f(0.0f, 0.0f, 1.0f))
, mMaxDistanceFromMesh(2.0f)
, mTolerance(0.5f)
, x90_(0.5f)
, mDistance(1.0f)
, mCreatureCondition_Direction(ELdrCreatureCondition_Direction(0))
, mRadius(0.6f)
, mCheckMesh(true)
, mUpToTarget(true)
, mCheckCreatures(true) {}

SLdrCreatureConditionUnobstructedPath::~SLdrCreatureConditionUnobstructedPath() {}

ETypedefInterfaceType SLdrCreatureConditionUnobstructedPath::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x28d5a413); }

void SLdrCreatureConditionUnobstructedPath::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionUnobstructedPath::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionUnobstructedPath > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionUnobstructedPath >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionUnobstructedPath::Load(SLdrCreatureConditionUnobstructedPath& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbfe237ac:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0x25b82ecc:
      to.mDirection = CVector3f(in);
      break;
    case 0x2a310860:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0xd994f53a:
      to.mMaxDistanceFromMesh = in.ReadReal32();
      break;
    case 0xfc35cadb:
      to.mTolerance = in.ReadReal32();
      break;
    case 0x543bd930:
      to.x90_ = in.ReadReal32();
      break;
    case 0xb724b0e1:
      to.mDistance = in.ReadReal32();
      break;
    case 0x300729d9:
      to.mCreatureCondition_Direction = LdrToEnum_CreatureCondition_Direction(in);
      break;
    case 0x570da563:
      to.mRadius = in.ReadReal32();
      break;
    case 0x1cd268ad:
      to.mCheckMesh = in.ReadBool();
      break;
    case 0x65f0d7d6:
      to.mUpToTarget = in.ReadBool();
      break;
    case 0xed66bc7c:
      to.mCheckCreatures = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionUnobstructedPath::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbfe237ac:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x2a310860:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionUnobstructedPath::DeepCopyTo(const SLdrCreatureConditionUnobstructedPath& from, SLdrCreatureConditionUnobstructedPath& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.mDirection = from.mDirection;
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  to.mMaxDistanceFromMesh = from.mMaxDistanceFromMesh;
  to.mTolerance = from.mTolerance;
  to.x90_ = from.x90_;
  to.mDistance = from.mDistance;
  to.mCreatureCondition_Direction = from.mCreatureCondition_Direction;
  to.mRadius = from.mRadius;
  to.mCheckMesh = from.mCheckMesh;
  to.mUpToTarget = from.mUpToTarget;
  to.mCheckCreatures = from.mCheckCreatures;
}

SLdrCreatureConditionUnobstructedPath SLdrCreatureConditionUnobstructedPath::MakeCopy(const SLdrCreatureConditionUnobstructedPath& from) {
  SLdrCreatureConditionUnobstructedPath copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionUnobstructedPath);
