// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRoomAcousticsMP1.hpp"

SLdrRoomAcousticsMP1::SLdrRoomAcousticsMP1()
: mVolScale(117)
, mRevHiColoration(0.0f)
, mRevHiMix(0.0f)
, mRevHiTime(0.0f)
, mRevHiDamping(0.0f)
, mRevHiPreDelay(0.0f)
, mRevHiCrosstalk(0.0f)
, mBaseDelay(0.0f)
, mVariation(0.0f)
, mPeriod(0.0f)
, mRevStdColoration(0.0f)
, mRevStdMix(0.0f)
, mRevStdTime(0.0f)
, mRevStdDamping(0.0f)
, mRevStdPreDelay(0.0f)
, mDelayL(0)
, mDelayR(0)
, mDelayS(0)
, mFeedbackL(0)
, mFeedbackR(0)
, mFeedbackS(0)
, mOutputL(0)
, mOutputR(0)
, mOutputS(0)
, mRevHi(false)
, mRevHiDis(false)
, mChorus(false)
, mRevStd(false)
, mRevStdDis(false)
, mDelay(false) {}

SLdrRoomAcousticsMP1::~SLdrRoomAcousticsMP1() {}

void SLdrRoomAcousticsMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRoomAcousticsMP1::Load(SLdrRoomAcousticsMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf6cb8abd:
      to.mVolScale = in.ReadInt32();
      break;
    case 0xfbd4098f:
      to.mRevHiColoration = in.ReadReal32();
      break;
    case 0xb8991467:
      to.mRevHiMix = in.ReadReal32();
      break;
    case 0x16eac442:
      to.mRevHiTime = in.ReadReal32();
      break;
    case 0x197c1a75:
      to.mRevHiDamping = in.ReadReal32();
      break;
    case 0x83997be9:
      to.mRevHiPreDelay = in.ReadReal32();
      break;
    case 0xe3ba5ef6:
      to.mRevHiCrosstalk = in.ReadReal32();
      break;
    case 0x9fc75f94:
      to.mBaseDelay = in.ReadReal32();
      break;
    case 0xfd6b8f6a:
      to.mVariation = in.ReadReal32();
      break;
    case 0xc129c99a:
      to.mPeriod = in.ReadReal32();
      break;
    case 0x98a3eca5:
      to.mRevStdColoration = in.ReadReal32();
      break;
    case 0x3e3e269f:
      to.mRevStdMix = in.ReadReal32();
      break;
    case 0xc977b3ec:
      to.mRevStdTime = in.ReadReal32();
      break;
    case 0xffe3f5df:
      to.mRevStdDamping = in.ReadReal32();
      break;
    case 0x42d38082:
      to.mRevStdPreDelay = in.ReadReal32();
      break;
    case 0x197ba273:
      to.mDelayL = in.ReadInt32();
      break;
    case 0xd4a35549:
      to.mDelayR = in.ReadInt32();
      break;
    case 0xaf24623a:
      to.mDelayS = in.ReadInt32();
      break;
    case 0x3da92c15:
      to.mFeedbackL = in.ReadInt32();
      break;
    case 0x772126e5:
      to.mFeedbackR = in.ReadInt32();
      break;
    case 0x0ce7edab:
      to.mFeedbackS = in.ReadInt32();
      break;
    case 0x90003ff6:
      to.mOutputL = in.ReadInt32();
      break;
    case 0x3aa04f0f:
      to.mOutputR = in.ReadInt32();
      break;
    case 0x098a90bf:
      to.mOutputS = in.ReadInt32();
      break;
    case 0x28842b62:
      to.mRevHi = in.ReadBool();
      break;
    case 0x6f04ebed:
      to.mRevHiDis = in.ReadBool();
      break;
    case 0xc988c651:
      to.mChorus = in.ReadBool();
      break;
    case 0x11c5b66f:
      to.mRevStd = in.ReadBool();
      break;
    case 0x72feff35:
      to.mRevStdDis = in.ReadBool();
      break;
    case 0xa3b340a0:
      to.mDelay = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRoomAcousticsMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRoomAcousticsMP1::DeepCopyTo(const SLdrRoomAcousticsMP1& from, SLdrRoomAcousticsMP1& to) {
  to.mVolScale = from.mVolScale;
  to.mRevHiColoration = from.mRevHiColoration;
  to.mRevHiMix = from.mRevHiMix;
  to.mRevHiTime = from.mRevHiTime;
  to.mRevHiDamping = from.mRevHiDamping;
  to.mRevHiPreDelay = from.mRevHiPreDelay;
  to.mRevHiCrosstalk = from.mRevHiCrosstalk;
  to.mBaseDelay = from.mBaseDelay;
  to.mVariation = from.mVariation;
  to.mPeriod = from.mPeriod;
  to.mRevStdColoration = from.mRevStdColoration;
  to.mRevStdMix = from.mRevStdMix;
  to.mRevStdTime = from.mRevStdTime;
  to.mRevStdDamping = from.mRevStdDamping;
  to.mRevStdPreDelay = from.mRevStdPreDelay;
  to.mDelayL = from.mDelayL;
  to.mDelayR = from.mDelayR;
  to.mDelayS = from.mDelayS;
  to.mFeedbackL = from.mFeedbackL;
  to.mFeedbackR = from.mFeedbackR;
  to.mFeedbackS = from.mFeedbackS;
  to.mOutputL = from.mOutputL;
  to.mOutputR = from.mOutputR;
  to.mOutputS = from.mOutputS;
  to.mRevHi = from.mRevHi;
  to.mRevHiDis = from.mRevHiDis;
  to.mChorus = from.mChorus;
  to.mRevStd = from.mRevStd;
  to.mRevStdDis = from.mRevStdDis;
  to.mDelay = from.mDelay;
}

SLdrRoomAcousticsMP1 SLdrRoomAcousticsMP1::MakeCopy(const SLdrRoomAcousticsMP1& from) {
  SLdrRoomAcousticsMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRoomAcousticsMP1);
