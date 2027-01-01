// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLoopedMotionBehaviorData.hpp"

SLdrLoopedMotionBehaviorData::SLdrLoopedMotionBehaviorData() {}

SLdrLoopedMotionBehaviorData::~SLdrLoopedMotionBehaviorData() {}

ETypedefInterfaceType SLdrLoopedMotionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd59638af); }

void SLdrLoopedMotionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLoopedMotionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrLoopedMotionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrLoopedMotionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLoopedMotionBehaviorData::Load(SLdrLoopedMotionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfa9602a9:
      to.mSpeedScale.AssignFromStream(in, context.GetArena());
      break;
    case 0x67b69d1c:
      to.mSideMotion.AssignFromStream(in, context.GetArena());
      break;
    case 0x9bb47604:
      to.mUpMotion.AssignFromStream(in, context.GetArena());
      break;
    case 0x147cda2f:
      to.mForwardMotion.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLoopedMotionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfa9602a9:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x67b69d1c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9bb47604:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x147cda2f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLoopedMotionBehaviorData::DeepCopyTo(const SLdrLoopedMotionBehaviorData& from, SLdrLoopedMotionBehaviorData& to) {
  to.mSpeedScale = from.mSpeedScale;
  to.mSideMotion = from.mSideMotion;
  to.mUpMotion = from.mUpMotion;
  to.mForwardMotion = from.mForwardMotion;
}

SLdrLoopedMotionBehaviorData SLdrLoopedMotionBehaviorData::MakeCopy(const SLdrLoopedMotionBehaviorData& from) {
  SLdrLoopedMotionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLoopedMotionBehaviorData);
