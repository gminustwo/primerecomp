// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMazeNodeMP1.hpp"

SLdrMazeNodeMP1::SLdrMazeNodeMP1()
: mCol(0)
, mRow(0)
, mSide(0)
, x38_(0) {}

SLdrMazeNodeMP1::~SLdrMazeNodeMP1() {}

void SLdrMazeNodeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMazeNodeMP1::Load(SLdrMazeNodeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bf22e16:
      SLdrVector_MP1Typedef::Load(to.mActorPos, in, context);
      break;
    case 0x748c3458:
      SLdrVector_MP1Typedef::Load(to.mTriggerPos, in, context);
      break;
    case 0x1d88e5f9:
      SLdrVector_MP1Typedef::Load(to.mEffectPos, in, context);
      break;
    case 0x7de31dd8:
      to.mCol = in.ReadInt32();
      break;
    case 0xe1243b23:
      to.mRow = in.ReadInt32();
      break;
    case 0x2915a8ca:
      to.mSide = in.ReadInt32();
      break;
    case 0x4b022ab5:
      to.x38_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMazeNodeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bf22e16:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x748c3458:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1d88e5f9:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMazeNodeMP1::DeepCopyTo(const SLdrMazeNodeMP1& from, SLdrMazeNodeMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mActorPos, to.mActorPos);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mTriggerPos, to.mTriggerPos);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mEffectPos, to.mEffectPos);
  to.mCol = from.mCol;
  to.mRow = from.mRow;
  to.mSide = from.mSide;
  to.x38_ = from.x38_;
}

SLdrMazeNodeMP1 SLdrMazeNodeMP1::MakeCopy(const SLdrMazeNodeMP1& from) {
  SLdrMazeNodeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMazeNodeMP1);
