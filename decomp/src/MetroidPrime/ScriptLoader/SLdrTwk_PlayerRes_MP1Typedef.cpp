// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_PlayerRes_MP1Typedef.hpp"

SLdrTwk_PlayerRes_MP1Typedef::SLdrTwk_PlayerRes_MP1Typedef()
: mMapIconA(rstl::string_l("TXTR_IconA"))
, mMapIconE(rstl::string_l("TXTR_IconE"))
, mMapIconG(rstl::string_l("TXTR_IconG"))
, mMapIconL(rstl::string_l("TXTR_IconL"))
, mMapIconM(rstl::string_l("TXTR_IconM"))
, mMapIconO(rstl::string_l("TXTR_IconO"))
, mMapIconR(rstl::string_l("TXTR_IconR"))
, mMapIconS(rstl::string_l("TXTR_IconS"))
, mMapIconT(rstl::string_l("TXTR_IconT"))
, mMapArrowUp1(rstl::string_l("TXTR_MapArrowUp1"))
, mMapArrowDown1(rstl::string_l("TXTR_MapArrowDown1"))
, mMapArrowUp2(rstl::string_l("TXTR_MapArrowUp2"))
, mMapArrowDown2(rstl::string_l("TXTR_MapArrowDown2"))
, mMapArrowUp3(rstl::string_l("TXTR_MapArrowUp3"))
, mMapArrowDown3(rstl::string_l("TXTR_MapArrowDown3"))
, mLStickN(rstl::string_l("LStickN"))
, mLStickU(rstl::string_l("LStickU"))
, mLStickUL(rstl::string_l("LStickUL"))
, mLStickL(rstl::string_l("LStickL"))
, mLStickDL(rstl::string_l("LStickDL"))
, mLStickD(rstl::string_l("LStickD"))
, mLStickDR(rstl::string_l("LStickDR"))
, mLStickR(rstl::string_l("LStickR"))
, mLStickUR(rstl::string_l("LStickUR"))
, mCStickN(rstl::string_l("CStickN"))
, mCStickU(rstl::string_l("CStickU"))
, mCStickUL(rstl::string_l("CStickUL"))
, mCStickL(rstl::string_l("CStickL"))
, mCStickDL(rstl::string_l("CStickDL"))
, mCStickD(rstl::string_l("CStickD"))
, mCStickDR(rstl::string_l("CStickDR"))
, mCStickR(rstl::string_l("CStickR"))
, mCStickUR(rstl::string_l("CStickUR"))
, mLTriggerOut(rstl::string_l("LTriggerOut"))
, mLTriggerIn(rstl::string_l("LTriggerIn"))
, mRTriggerOut(rstl::string_l("RTriggerOut"))
, mRTriggerIn(rstl::string_l("RTriggerIn"))
, mStartButton0(rstl::string_l("StartButtonOut"))
, mStartButton1(rstl::string_l("StartButtonOut"))
, mAButton0(rstl::string_l("AButtonIn"))
, mAButton1(rstl::string_l("AButtonIn"))
, mBButton0(rstl::string_l("BButtonIn"))
, mBButton1(rstl::string_l("BButtonIn"))
, mXButton0(rstl::string_l("XButtonOut"))
, mXButton1(rstl::string_l("XButtonOut"))
, mYButton0(rstl::string_l("YButtonOut"))
, mYButton1(rstl::string_l("YButtonOut"))
, mCinematicMoveOutofIntoPlayerDistance(5.0f) {}

SLdrTwk_PlayerRes_MP1Typedef::~SLdrTwk_PlayerRes_MP1Typedef() {}

void SLdrTwk_PlayerRes_MP1Typedef::Load(SLdrTwk_PlayerRes_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18938597:
      to.mMapIconA = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x232ff39e:
      to.mMapIconE = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x597a0497:
      to.mMapIconG = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xa77cc046:
      to.mMapIconL = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd5e7b7a4:
      to.mMapIconM = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd1f16a09:
      to.mMapIconO = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf3613d35:
      to.mMapIconR = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x55363e12:
      to.mMapIconS = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xa7ad98c8:
      to.mMapIconT = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x05bbb4b7:
      to.mMapArrowUp1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x815e3534:
      to.mMapArrowDown1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x0fdd7b68:
      to.mMapArrowUp2 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x00a8280d:
      to.mMapArrowDown2 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3efaaefa:
      to.mMapArrowUp3 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe858e728:
      to.mMapArrowDown3 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xdf2c8077:
      to.mLStickN = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x84ef6cf1:
      to.mLStickU = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd35da8ee:
      to.mLStickUL = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb8468e57:
      to.mLStickL = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb4667bf4:
      to.mLStickDL = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb9aa2654:
      to.mLStickD = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xef80b08e:
      to.mLStickDR = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe3c6c074:
      to.mLStickR = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x5d4ebc24:
      to.mLStickUR = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x4db15244:
      to.mCStickN = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc34520a0:
      to.mCStickU = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x6c5b4678:
      to.mCStickUL = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb2400f38:
      to.mCStickL = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xdbedb264:
      to.mCStickDL = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x1dbd4815:
      to.mCStickD = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc16ea431:
      to.mCStickDR = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x4d59b141:
      to.mCStickR = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe756b8bb:
      to.mCStickUR = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x5d3b3e3c:
      to.mLTriggerOut = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x47f9b8c0:
      to.mLTriggerIn = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xfc138326:
      to.mRTriggerOut = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7e7765b2:
      to.mRTriggerIn = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7a53ad47:
      to.mStartButton0 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x42f6877f:
      to.mStartButton1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x48597751:
      to.mAButton0 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xfc3f5f48:
      to.mAButton1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xcb2c5b8f:
      to.mBButton0 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x1743b958:
      to.mBButton1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x58cb01e8:
      to.mXButton0 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x1fcda578:
      to.mXButton1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7ed5223b:
      to.mYButton0 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x01f463fd:
      to.mYButton1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3568ff1e:
      SLdrTwk_TBallTransitionResources_MP1Typedef::Load(to.mTwk_TBallTransitionResources, in, context);
      break;
    case 0x5f8a42f4:
      SLdrTwk_TCinematicResources_MP1Typedef::Load(to.mTwk_TCinematicResources, in, context);
      break;
    case 0x53f54e33:
      to.mCinematicMoveOutofIntoPlayerDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_PlayerRes_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3568ff1e:
      size += SLdrTwk_TBallTransitionResources_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5f8a42f4:
      size += SLdrTwk_TCinematicResources_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_PlayerRes_MP1Typedef::DeepCopyTo(const SLdrTwk_PlayerRes_MP1Typedef& from, SLdrTwk_PlayerRes_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mMapIconA, to.mMapIconA);
  NScriptLoader::DeepCopy(from.mMapIconE, to.mMapIconE);
  NScriptLoader::DeepCopy(from.mMapIconG, to.mMapIconG);
  NScriptLoader::DeepCopy(from.mMapIconL, to.mMapIconL);
  NScriptLoader::DeepCopy(from.mMapIconM, to.mMapIconM);
  NScriptLoader::DeepCopy(from.mMapIconO, to.mMapIconO);
  NScriptLoader::DeepCopy(from.mMapIconR, to.mMapIconR);
  NScriptLoader::DeepCopy(from.mMapIconS, to.mMapIconS);
  NScriptLoader::DeepCopy(from.mMapIconT, to.mMapIconT);
  NScriptLoader::DeepCopy(from.mMapArrowUp1, to.mMapArrowUp1);
  NScriptLoader::DeepCopy(from.mMapArrowDown1, to.mMapArrowDown1);
  NScriptLoader::DeepCopy(from.mMapArrowUp2, to.mMapArrowUp2);
  NScriptLoader::DeepCopy(from.mMapArrowDown2, to.mMapArrowDown2);
  NScriptLoader::DeepCopy(from.mMapArrowUp3, to.mMapArrowUp3);
  NScriptLoader::DeepCopy(from.mMapArrowDown3, to.mMapArrowDown3);
  NScriptLoader::DeepCopy(from.mLStickN, to.mLStickN);
  NScriptLoader::DeepCopy(from.mLStickU, to.mLStickU);
  NScriptLoader::DeepCopy(from.mLStickUL, to.mLStickUL);
  NScriptLoader::DeepCopy(from.mLStickL, to.mLStickL);
  NScriptLoader::DeepCopy(from.mLStickDL, to.mLStickDL);
  NScriptLoader::DeepCopy(from.mLStickD, to.mLStickD);
  NScriptLoader::DeepCopy(from.mLStickDR, to.mLStickDR);
  NScriptLoader::DeepCopy(from.mLStickR, to.mLStickR);
  NScriptLoader::DeepCopy(from.mLStickUR, to.mLStickUR);
  NScriptLoader::DeepCopy(from.mCStickN, to.mCStickN);
  NScriptLoader::DeepCopy(from.mCStickU, to.mCStickU);
  NScriptLoader::DeepCopy(from.mCStickUL, to.mCStickUL);
  NScriptLoader::DeepCopy(from.mCStickL, to.mCStickL);
  NScriptLoader::DeepCopy(from.mCStickDL, to.mCStickDL);
  NScriptLoader::DeepCopy(from.mCStickD, to.mCStickD);
  NScriptLoader::DeepCopy(from.mCStickDR, to.mCStickDR);
  NScriptLoader::DeepCopy(from.mCStickR, to.mCStickR);
  NScriptLoader::DeepCopy(from.mCStickUR, to.mCStickUR);
  NScriptLoader::DeepCopy(from.mLTriggerOut, to.mLTriggerOut);
  NScriptLoader::DeepCopy(from.mLTriggerIn, to.mLTriggerIn);
  NScriptLoader::DeepCopy(from.mRTriggerOut, to.mRTriggerOut);
  NScriptLoader::DeepCopy(from.mRTriggerIn, to.mRTriggerIn);
  NScriptLoader::DeepCopy(from.mStartButton0, to.mStartButton0);
  NScriptLoader::DeepCopy(from.mStartButton1, to.mStartButton1);
  NScriptLoader::DeepCopy(from.mAButton0, to.mAButton0);
  NScriptLoader::DeepCopy(from.mAButton1, to.mAButton1);
  NScriptLoader::DeepCopy(from.mBButton0, to.mBButton0);
  NScriptLoader::DeepCopy(from.mBButton1, to.mBButton1);
  NScriptLoader::DeepCopy(from.mXButton0, to.mXButton0);
  NScriptLoader::DeepCopy(from.mXButton1, to.mXButton1);
  NScriptLoader::DeepCopy(from.mYButton0, to.mYButton0);
  NScriptLoader::DeepCopy(from.mYButton1, to.mYButton1);
  SLdrTwk_TBallTransitionResources_MP1Typedef::DeepCopyTo(from.mTwk_TBallTransitionResources, to.mTwk_TBallTransitionResources);
  SLdrTwk_TCinematicResources_MP1Typedef::DeepCopyTo(from.mTwk_TCinematicResources, to.mTwk_TCinematicResources);
  to.mCinematicMoveOutofIntoPlayerDistance = from.mCinematicMoveOutofIntoPlayerDistance;
}

SLdrTwk_PlayerRes_MP1Typedef SLdrTwk_PlayerRes_MP1Typedef::MakeCopy(const SLdrTwk_PlayerRes_MP1Typedef& from) {
  SLdrTwk_PlayerRes_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
