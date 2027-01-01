// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionalityData.hpp"

SLdrScriptedMotionDirectionalityData::SLdrScriptedMotionDirectionalityData()
: mReverse(false)
, mPingPong(false)
, mLoop(false) {}

SLdrScriptedMotionDirectionalityData::~SLdrScriptedMotionDirectionalityData() {}

void SLdrScriptedMotionDirectionalityData::Load(SLdrScriptedMotionDirectionalityData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf7a0085c:
      to.mReverse = in.ReadBool();
      break;
    case 0xd0649078:
      to.mPingPong = in.ReadBool();
      break;
    case 0x376d0ed1:
      to.mLoop = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionDirectionalityData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionDirectionalityData::DeepCopyTo(const SLdrScriptedMotionDirectionalityData& from, SLdrScriptedMotionDirectionalityData& to) {
  to.mReverse = from.mReverse;
  to.mPingPong = from.mPingPong;
  to.mLoop = from.mLoop;
}

SLdrScriptedMotionDirectionalityData SLdrScriptedMotionDirectionalityData::MakeCopy(const SLdrScriptedMotionDirectionalityData& from) {
  SLdrScriptedMotionDirectionalityData copy;
  DeepCopyTo(from, copy);
  return copy;
}
