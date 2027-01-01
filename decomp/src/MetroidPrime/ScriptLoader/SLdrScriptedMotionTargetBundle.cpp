// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTargetBundle.hpp"

SLdrScriptedMotionTargetBundle::SLdrScriptedMotionTargetBundle()
: x0_(CDataEnumValue::Invalid())
, mScriptedMotionTarget(ELdrScriptedMotionTarget(0)) {}

SLdrScriptedMotionTargetBundle::~SLdrScriptedMotionTargetBundle() {}

void SLdrScriptedMotionTargetBundle::Load(SLdrScriptedMotionTargetBundle& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfd3932c9:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x4332de5f:
      to.mScriptedMotionTarget = LdrToEnum_ScriptedMotionTarget(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionTargetBundle::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionTargetBundle::DeepCopyTo(const SLdrScriptedMotionTargetBundle& from, SLdrScriptedMotionTargetBundle& to) {
  to.x0_ = from.x0_;
  to.mScriptedMotionTarget = from.mScriptedMotionTarget;
}

SLdrScriptedMotionTargetBundle SLdrScriptedMotionTargetBundle::MakeCopy(const SLdrScriptedMotionTargetBundle& from) {
  SLdrScriptedMotionTargetBundle copy;
  DeepCopyTo(from, copy);
  return copy;
}
