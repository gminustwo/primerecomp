// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVisorGooMP1.hpp"

SLdrVisorGooMP1::SLdrVisorGooMP1()
: mParticle(CObjectId::Invalid())
, mElectric(CObjectId::Invalid())
, mSfx(CObjectId::Invalid())
, mMinRange(1.0f)
, mMaxRange(8.0f)
, mChanceMinRange(4e+01f)
, mChanceMaxRange(2e+01f)
, mNoViewCheck(false) {}

SLdrVisorGooMP1::~SLdrVisorGooMP1() {}

void SLdrVisorGooMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVisorGooMP1::Load(SLdrVisorGooMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x58e230a7:
      to.mParticle = CObjectId(in);
      break;
    case 0x6d7f9040:
      to.mElectric = CObjectId(in);
      break;
    case 0x417336c3:
      SLdrColor_MP1Typedef::Load(to.mColor, in, context);
      break;
    case 0x6a664d63:
      to.mSfx = CObjectId(in);
      break;
    case 0xfb6bc193:
      to.mMinRange = in.ReadReal32();
      break;
    case 0x95879015:
      to.mMaxRange = in.ReadReal32();
      break;
    case 0x86de8ce1:
      to.mChanceMinRange = in.ReadReal32();
      break;
    case 0xce977402:
      to.mChanceMaxRange = in.ReadReal32();
      break;
    case 0xaabf7c2b:
      to.mNoViewCheck = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVisorGooMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x417336c3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVisorGooMP1::DeepCopyTo(const SLdrVisorGooMP1& from, SLdrVisorGooMP1& to) {
  to.mParticle = from.mParticle;
  to.mElectric = from.mElectric;
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColor, to.mColor);
  to.mSfx = from.mSfx;
  to.mMinRange = from.mMinRange;
  to.mMaxRange = from.mMaxRange;
  to.mChanceMinRange = from.mChanceMinRange;
  to.mChanceMaxRange = from.mChanceMaxRange;
  to.mNoViewCheck = from.mNoViewCheck;
}

SLdrVisorGooMP1 SLdrVisorGooMP1::MakeCopy(const SLdrVisorGooMP1& from) {
  SLdrVisorGooMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVisorGooMP1);
