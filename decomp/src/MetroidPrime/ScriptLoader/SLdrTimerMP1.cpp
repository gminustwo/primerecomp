// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimerMP1.hpp"

SLdrTimerMP1::SLdrTimerMP1()
: mStartTime(5.0f)
, mMaxRandDelay(0.0f)
, mLoop(false)
, mAutoStart(false)
, x12_(false) {}

SLdrTimerMP1::~SLdrTimerMP1() {}

void SLdrTimerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimerMP1::Load(SLdrTimerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfb2a2cf0:
      to.mStartTime = in.ReadReal32();
      break;
    case 0x35c8fdd3:
      to.mMaxRandDelay = in.ReadReal32();
      break;
    case 0x79f25d24:
      to.mLoop = in.ReadBool();
      break;
    case 0xd0ecc8ea:
      to.mAutoStart = in.ReadBool();
      break;
    case 0x75ce4b13:
      to.x12_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimerMP1::DeepCopyTo(const SLdrTimerMP1& from, SLdrTimerMP1& to) {
  to.mStartTime = from.mStartTime;
  to.mMaxRandDelay = from.mMaxRandDelay;
  to.mLoop = from.mLoop;
  to.mAutoStart = from.mAutoStart;
  to.x12_ = from.x12_;
}

SLdrTimerMP1 SLdrTimerMP1::MakeCopy(const SLdrTimerMP1& from) {
  SLdrTimerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimerMP1);
