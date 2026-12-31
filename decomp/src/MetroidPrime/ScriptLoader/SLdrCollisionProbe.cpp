// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionProbe.hpp"

SLdrCollisionProbe::SLdrCollisionProbe()
: mDirection(CVector3f(0.0f, 0.0f, 1.0f))
, mLength(2e+01f)
, mTargetExtraLength(0.0f)
, mStartOffset(0.0f)
, mRadius(0.0f)
, mMaterialTypeEnum(ELdrMaterialTypeEnum(0))
, mHitOffset(0.0f)
, mCollisionProbeOrientation(ELdrCollisionProbeOrientation(0))
, mMinTargetDistance(0.0f)
, mMaxTargetDistance(9999999.0f)
, mMaxYaw(45.0f)
, mMaxPitch(45.0f)
, mPeriod(0.01666f)
, mExcludeMaterial(false)
, mCheckTargetDistance(false)
, mCheckYaw(false)
, mCheckPitch(false) {}

SLdrCollisionProbe::~SLdrCollisionProbe() {}

void SLdrCollisionProbe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCollisionProbe::Load(SLdrCollisionProbe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x81b4f41a:
      to.mDirection = CVector3f(in);
      break;
    case 0xff3f1bf7:
      to.x18_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x57ce94fe:
      to.mLength = in.ReadReal32();
      break;
    case 0x129ea1f3:
      to.mTargetExtraLength = in.ReadReal32();
      break;
    case 0x554f37ff:
      to.mStartOffset = in.ReadReal32();
      break;
    case 0x242e3c1a:
      to.mRadius = in.ReadReal32();
      break;
    case 0x3ddbbf14:
      to.mMaterialTypeEnum = LdrToEnum_MaterialTypeEnum(in);
      break;
    case 0x97d3a669:
      to.mHitOffset = in.ReadReal32();
      break;
    case 0xea32546a:
      to.mCollisionProbeOrientation = LdrToEnum_CollisionProbeOrientation(in);
      break;
    case 0x9d8c21d9:
      to.mMinTargetDistance = in.ReadReal32();
      break;
    case 0x967a395e:
      to.mMaxTargetDistance = in.ReadReal32();
      break;
    case 0x7e5402ea:
      to.mMaxYaw = in.ReadReal32();
      break;
    case 0xf7c15b5c:
      to.mMaxPitch = in.ReadReal32();
      break;
    case 0x7fcd3c37:
      to.mPeriod = in.ReadReal32();
      break;
    case 0x7c8a6f8e:
      to.mExcludeMaterial = in.ReadBool();
      break;
    case 0x12768cd6:
      to.mCheckTargetDistance = in.ReadBool();
      break;
    case 0x8b982f3c:
      to.mCheckYaw = in.ReadBool();
      break;
    case 0xd0a469d8:
      to.mCheckPitch = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionProbe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xff3f1bf7:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionProbe::DeepCopyTo(const SLdrCollisionProbe& from, SLdrCollisionProbe& to) {
  to.mDirection = from.mDirection;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.mLength = from.mLength;
  to.mTargetExtraLength = from.mTargetExtraLength;
  to.mStartOffset = from.mStartOffset;
  to.mRadius = from.mRadius;
  to.mMaterialTypeEnum = from.mMaterialTypeEnum;
  to.mHitOffset = from.mHitOffset;
  to.mCollisionProbeOrientation = from.mCollisionProbeOrientation;
  to.mMinTargetDistance = from.mMinTargetDistance;
  to.mMaxTargetDistance = from.mMaxTargetDistance;
  to.mMaxYaw = from.mMaxYaw;
  to.mMaxPitch = from.mMaxPitch;
  to.mPeriod = from.mPeriod;
  to.mExcludeMaterial = from.mExcludeMaterial;
  to.mCheckTargetDistance = from.mCheckTargetDistance;
  to.mCheckYaw = from.mCheckYaw;
  to.mCheckPitch = from.mCheckPitch;
}

SLdrCollisionProbe SLdrCollisionProbe::MakeCopy(const SLdrCollisionProbe& from) {
  SLdrCollisionProbe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCollisionProbe);
