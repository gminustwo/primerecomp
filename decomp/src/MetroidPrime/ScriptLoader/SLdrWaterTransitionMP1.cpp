// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterTransitionMP1.hpp"

SLdrWaterTransitionMP1::SLdrWaterTransitionMP1()
: x48_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x58_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f)) {}

SLdrWaterTransitionMP1::~SLdrWaterTransitionMP1() {}

void SLdrWaterTransitionMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWaterTransitionMP1::Load(SLdrWaterTransitionMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeeea2ba0:
      SLdrWaterTransitionOptionsMP1::Load(to.mWaterTransitionOptionsMP1, in, context);
      break;
    case 0x18839534:
      SLdrWaterTransitonSelectionsMP1::Load(to.mWaterTransitonSelectionsMP1, in, context);
      break;
    case 0xd06a359d:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x50938874:
      to.x48_ = CColor4f(in);
      break;
    case 0x9d4c5317:
      to.x58_ = CColor4f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterTransitionMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeeea2ba0:
      size += SLdrWaterTransitionOptionsMP1::CalculateAllocatedMemorySize(in);
      break;
    case 0x18839534:
      size += SLdrWaterTransitonSelectionsMP1::CalculateAllocatedMemorySize(in);
      break;
    case 0xd06a359d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWaterTransitionMP1::DeepCopyTo(const SLdrWaterTransitionMP1& from, SLdrWaterTransitionMP1& to) {
  SLdrWaterTransitionOptionsMP1::DeepCopyTo(from.mWaterTransitionOptionsMP1, to.mWaterTransitionOptionsMP1);
  SLdrWaterTransitonSelectionsMP1::DeepCopyTo(from.mWaterTransitonSelectionsMP1, to.mWaterTransitonSelectionsMP1);
  to.mSpline = from.mSpline;
  to.x48_ = from.x48_;
  to.x58_ = from.x58_;
}

SLdrWaterTransitionMP1 SLdrWaterTransitionMP1::MakeCopy(const SLdrWaterTransitionMP1& from) {
  SLdrWaterTransitionMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWaterTransitionMP1);
