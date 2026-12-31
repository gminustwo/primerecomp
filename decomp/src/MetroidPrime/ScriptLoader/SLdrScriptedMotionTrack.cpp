// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTrack.hpp"

SLdrScriptedMotionTrack::SLdrScriptedMotionTrack() {}

SLdrScriptedMotionTrack::~SLdrScriptedMotionTrack() {}

void SLdrScriptedMotionTrack::Load(SLdrScriptedMotionTrack& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xde5e4225:
      SLdrScriptedMotionCommonDefiniteData::Load(to.mScriptedMotionCommonDefiniteData, in, context);
      break;
    case 0xcf39b403:
      NScriptLoader::LoadTypedefs(to.x20_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionTrack::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xde5e4225:
      size += SLdrScriptedMotionCommonDefiniteData::CalculateAllocatedMemorySize(in);
      break;
    case 0xcf39b403:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIScriptedMotionControl > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionTrack::DeepCopyTo(const SLdrScriptedMotionTrack& from, SLdrScriptedMotionTrack& to) {
  SLdrScriptedMotionCommonDefiniteData::DeepCopyTo(from.mScriptedMotionCommonDefiniteData, to.mScriptedMotionCommonDefiniteData);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
}

SLdrScriptedMotionTrack SLdrScriptedMotionTrack::MakeCopy(const SLdrScriptedMotionTrack& from) {
  SLdrScriptedMotionTrack copy;
  DeepCopyTo(from, copy);
  return copy;
}
