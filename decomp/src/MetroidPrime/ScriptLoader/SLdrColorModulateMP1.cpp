// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorModulateMP1.hpp"

SLdrColorModulateMP1::SLdrColorModulateMP1()
: x98_(1.0f)
, x9c_(1.0f)
, mBlend_Mode(ELdrBlend_Mode_MP1Enum(0))
, mTimeA2B(1.0f)
, mTimeB2A(1.0f)
, mDoReverse(false)
, mResetTargetWhenDone(false)
, mDepthCompare(true)
, mDepthUpdate(true)
, mDepthBackwards(false)
, xb1_(false)
, xb2_(false)
, xb3_(false)
, xb4_(false)
, xb5_(false) {}

SLdrColorModulateMP1::~SLdrColorModulateMP1() {}

void SLdrColorModulateMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrColorModulateMP1::Load(SLdrColorModulateMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e9d55ff:
      SLdrColor_MP1Typedef::Load(to.mColorA, in, context);
      break;
    case 0x3f7113d9:
      SLdrColor_MP1Typedef::Load(to.mColorB, in, context);
      break;
    case 0x2e456002:
      to.x28_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb031a3b8:
      to.x60_.AssignFromStream(in, context.GetArena());
      break;
    case 0x5b75f4b0:
      to.x98_ = in.ReadReal32();
      break;
    case 0xf936079e:
      to.x9c_ = in.ReadReal32();
      break;
    case 0x3d76c67c:
      to.mBlend_Mode = LdrToEnum_Blend_Mode_MP1Enum(in);
      break;
    case 0x23fc9f0d:
      to.mTimeA2B = in.ReadReal32();
      break;
    case 0xd8f7b602:
      to.mTimeB2A = in.ReadReal32();
      break;
    case 0x976a1cfc:
      to.mDoReverse = in.ReadBool();
      break;
    case 0xa51953a4:
      to.mResetTargetWhenDone = in.ReadBool();
      break;
    case 0xee2b08a7:
      to.mDepthCompare = in.ReadBool();
      break;
    case 0x48c52c78:
      to.mDepthUpdate = in.ReadBool();
      break;
    case 0x22ec5b19:
      to.mDepthBackwards = in.ReadBool();
      break;
    case 0x3fff0f45:
      to.xb1_ = in.ReadBool();
      break;
    case 0xf7d4111c:
      to.xb2_ = in.ReadBool();
      break;
    case 0xeecd6985:
      to.xb3_ = in.ReadBool();
      break;
    case 0xf41e2ca0:
      to.xb4_ = in.ReadBool();
      break;
    case 0xbc6c51a1:
      to.xb5_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorModulateMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e9d55ff:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3f7113d9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2e456002:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xb031a3b8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrColorModulateMP1::DeepCopyTo(const SLdrColorModulateMP1& from, SLdrColorModulateMP1& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColorA, to.mColorA);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColorB, to.mColorB);
  to.x28_ = from.x28_;
  to.x60_ = from.x60_;
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.mBlend_Mode = from.mBlend_Mode;
  to.mTimeA2B = from.mTimeA2B;
  to.mTimeB2A = from.mTimeB2A;
  to.mDoReverse = from.mDoReverse;
  to.mResetTargetWhenDone = from.mResetTargetWhenDone;
  to.mDepthCompare = from.mDepthCompare;
  to.mDepthUpdate = from.mDepthUpdate;
  to.mDepthBackwards = from.mDepthBackwards;
  to.xb1_ = from.xb1_;
  to.xb2_ = from.xb2_;
  to.xb3_ = from.xb3_;
  to.xb4_ = from.xb4_;
  to.xb5_ = from.xb5_;
}

SLdrColorModulateMP1 SLdrColorModulateMP1::MakeCopy(const SLdrColorModulateMP1& from) {
  SLdrColorModulateMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrColorModulateMP1);
