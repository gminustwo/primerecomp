// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCoordinateSpaceBundle.hpp"

SLdrScriptedMotionCoordinateSpaceBundle::SLdrScriptedMotionCoordinateSpaceBundle()
: mScriptedMotionCoordinateSpace(ELdrScriptedMotionCoordinateSpace(0)) {}

SLdrScriptedMotionCoordinateSpaceBundle::~SLdrScriptedMotionCoordinateSpaceBundle() {}

void SLdrScriptedMotionCoordinateSpaceBundle::Load(SLdrScriptedMotionCoordinateSpaceBundle& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5eed5d0a:
      SLdrScriptedMotionTargetBundle::Load(to.mScriptedMotionTargetBundle, in, context);
      break;
    case 0x4e663754:
      to.mScriptedMotionCoordinateSpace = LdrToEnum_ScriptedMotionCoordinateSpace(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionCoordinateSpaceBundle::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5eed5d0a:
      size += SLdrScriptedMotionTargetBundle::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionCoordinateSpaceBundle::DeepCopyTo(const SLdrScriptedMotionCoordinateSpaceBundle& from, SLdrScriptedMotionCoordinateSpaceBundle& to) {
  SLdrScriptedMotionTargetBundle::DeepCopyTo(from.mScriptedMotionTargetBundle, to.mScriptedMotionTargetBundle);
  to.mScriptedMotionCoordinateSpace = from.mScriptedMotionCoordinateSpace;
}

SLdrScriptedMotionCoordinateSpaceBundle SLdrScriptedMotionCoordinateSpaceBundle::MakeCopy(const SLdrScriptedMotionCoordinateSpaceBundle& from) {
  SLdrScriptedMotionCoordinateSpaceBundle copy;
  DeepCopyTo(from, copy);
  return copy;
}
