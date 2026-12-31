// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraInterpolation.hpp"

SLdrCameraInterpolation::SLdrCameraInterpolation()
: mEnabled(true)
, mUseBehaviors(false) {}

SLdrCameraInterpolation::~SLdrCameraInterpolation() {}

void SLdrCameraInterpolation::Load(SLdrCameraInterpolation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce268e09:
      SLdrInterpolationOptions::Load(to.mInterpolationOptions, in, context);
      break;
    case 0x559fd504:
      SLdrMotionInterpolationMethod::Load(to.mMotionInterpolationMethod, in, context);
      break;
    case 0xc49c17b1:
      SLdrOrientationInterpolationMethod::Load(to.mOrientationInterpolationMethod, in, context);
      break;
    case 0x44dd36c9:
      SLdrFOVInterpolationMethod::Load(to.mFOVInterpolationMethod, in, context);
      break;
    case 0x167a4221:
      NScriptLoader::LoadTypedefs(to.mBehaviors, in, context);
      break;
    case 0x5c4e0bc1:
      to.mEnabled = in.ReadBool();
      break;
    case 0xc2af21bd:
      to.mUseBehaviors = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraInterpolation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce268e09:
      size += SLdrInterpolationOptions::CalculateAllocatedMemorySize(in);
      break;
    case 0x559fd504:
      size += SLdrMotionInterpolationMethod::CalculateAllocatedMemorySize(in);
      break;
    case 0xc49c17b1:
      size += SLdrOrientationInterpolationMethod::CalculateAllocatedMemorySize(in);
      break;
    case 0x44dd36c9:
      size += SLdrFOVInterpolationMethod::CalculateAllocatedMemorySize(in);
      break;
    case 0x167a4221:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICameraBehaviorData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraInterpolation::DeepCopyTo(const SLdrCameraInterpolation& from, SLdrCameraInterpolation& to) {
  SLdrInterpolationOptions::DeepCopyTo(from.mInterpolationOptions, to.mInterpolationOptions);
  SLdrMotionInterpolationMethod::DeepCopyTo(from.mMotionInterpolationMethod, to.mMotionInterpolationMethod);
  SLdrOrientationInterpolationMethod::DeepCopyTo(from.mOrientationInterpolationMethod, to.mOrientationInterpolationMethod);
  SLdrFOVInterpolationMethod::DeepCopyTo(from.mFOVInterpolationMethod, to.mFOVInterpolationMethod);
  NScriptLoader::DeepCopy(from.mBehaviors, to.mBehaviors);
  to.mEnabled = from.mEnabled;
  to.mUseBehaviors = from.mUseBehaviors;
}

SLdrCameraInterpolation SLdrCameraInterpolation::MakeCopy(const SLdrCameraInterpolation& from) {
  SLdrCameraInterpolation copy;
  DeepCopyTo(from, copy);
  return copy;
}
