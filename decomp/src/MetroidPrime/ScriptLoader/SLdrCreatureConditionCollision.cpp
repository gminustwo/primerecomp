// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionCollision.hpp"

SLdrCreatureConditionCollision::SLdrCreatureConditionCollision()
: mDirection(CVector3f(0.0f, 0.0f, 1.0f))
, mCreatureCondition_Direction(ELdrCreatureCondition_Direction(0))
, mDistance(5.0f)
, mDistanceFromTarget(0.0f)
, mSweep(true)
, mUpToTarget(false) {}

SLdrCreatureConditionCollision::~SLdrCreatureConditionCollision() {}

ETypedefInterfaceType SLdrCreatureConditionCollision::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x23eec03b); }

void SLdrCreatureConditionCollision::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionCollision::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionCollision > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionCollision >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionCollision::Load(SLdrCreatureConditionCollision& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x00e55ba2:
      to.mShape = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x5fd9eead:
      SLdrCollisionFilters::Load(to.mIncludeFilters, in, context);
      break;
    case 0x7f15408b:
      SLdrCollisionFilters::Load(to.mExcludeFilters, in, context);
      break;
    case 0xc5762932:
      to.mDirection = CVector3f(in);
      break;
    case 0x870230eb:
      to.mCreatureCondition_Direction = LdrToEnum_CreatureCondition_Direction(in);
      break;
    case 0x38574b87:
      to.mDistance = in.ReadReal32();
      break;
    case 0x552f7575:
      to.mDistanceFromTarget = in.ReadReal32();
      break;
    case 0x7df1282d:
      to.mSweep = in.ReadBool();
      break;
    case 0x0cd89481:
      to.mUpToTarget = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionCollision::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x00e55ba2:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x5fd9eead:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0x7f15408b:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionCollision::DeepCopyTo(const SLdrCreatureConditionCollision& from, SLdrCreatureConditionCollision& to) {
  NScriptLoader::DeepCopy(from.mShape, to.mShape);
  SLdrCollisionFilters::DeepCopyTo(from.mIncludeFilters, to.mIncludeFilters);
  SLdrCollisionFilters::DeepCopyTo(from.mExcludeFilters, to.mExcludeFilters);
  to.mDirection = from.mDirection;
  to.mCreatureCondition_Direction = from.mCreatureCondition_Direction;
  to.mDistance = from.mDistance;
  to.mDistanceFromTarget = from.mDistanceFromTarget;
  to.mSweep = from.mSweep;
  to.mUpToTarget = from.mUpToTarget;
}

SLdrCreatureConditionCollision SLdrCreatureConditionCollision::MakeCopy(const SLdrCreatureConditionCollision& from) {
  SLdrCreatureConditionCollision copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionCollision);
