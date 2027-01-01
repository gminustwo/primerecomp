// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLocomotionModeControl.hpp"

SLdrLocomotionModeControl::SLdrLocomotionModeControl()
: x0_(4.0f)
, x4_(1e+01f)
, x8_(0.25f)
, mTurnToFaceTargetThreshold(3e+01f) {}

SLdrLocomotionModeControl::~SLdrLocomotionModeControl() {}

void SLdrLocomotionModeControl::Load(SLdrLocomotionModeControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b1fe73d:
      to.x0_ = in.ReadReal32();
      break;
    case 0x36281531:
      to.x4_ = in.ReadReal32();
      break;
    case 0xcdd11874:
      to.x8_ = in.ReadReal32();
      break;
    case 0xa7667d9d:
      to.mTurnToFaceTargetThreshold = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLocomotionModeControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLocomotionModeControl::DeepCopyTo(const SLdrLocomotionModeControl& from, SLdrLocomotionModeControl& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.mTurnToFaceTargetThreshold = from.mTurnToFaceTargetThreshold;
}

SLdrLocomotionModeControl SLdrLocomotionModeControl::MakeCopy(const SLdrLocomotionModeControl& from) {
  SLdrLocomotionModeControl copy;
  DeepCopyTo(from, copy);
  return copy;
}
