#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TBallTransitionResources_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TCinematicResources_MP1Typedef.hpp"

struct SLdrTwk_PlayerRes_MP1Typedef final {
  rstl::string mMapIconA;
  rstl::string mMapIconE;
  rstl::string mMapIconG;
  rstl::string mMapIconL;
  rstl::string mMapIconM;
  rstl::string mMapIconO;
  rstl::string mMapIconR;
  rstl::string mMapIconS;
  rstl::string mMapIconT;
  rstl::string mMapArrowUp1;
  rstl::string mMapArrowDown1;
  rstl::string mMapArrowUp2;
  rstl::string mMapArrowDown2;
  rstl::string mMapArrowUp3;
  rstl::string mMapArrowDown3;
  rstl::string mLStickN;
  rstl::string mLStickU;
  rstl::string mLStickUL;
  rstl::string mLStickL;
  rstl::string mLStickDL;
  rstl::string mLStickD;
  rstl::string mLStickDR;
  rstl::string mLStickR;
  rstl::string mLStickUR;
  rstl::string mCStickN;
  rstl::string mCStickU;
  rstl::string mCStickUL;
  rstl::string mCStickL;
  rstl::string mCStickDL;
  rstl::string mCStickD;
  rstl::string mCStickDR;
  rstl::string mCStickR;
  rstl::string mCStickUR;
  rstl::string mLTriggerOut;
  rstl::string mLTriggerIn;
  rstl::string mRTriggerOut;
  rstl::string mRTriggerIn;
  rstl::string mStartButton0;
  rstl::string mStartButton1;
  rstl::string mAButton0;
  rstl::string mAButton1;
  rstl::string mBButton0;
  rstl::string mBButton1;
  rstl::string mXButton0;
  rstl::string mXButton1;
  rstl::string mYButton0;
  rstl::string mYButton1;
  SLdrTwk_TBallTransitionResources_MP1Typedef mTwk_TBallTransitionResources;
  SLdrTwk_TCinematicResources_MP1Typedef mTwk_TCinematicResources;
  float mCinematicMoveOutofIntoPlayerDistance;

  SLdrTwk_PlayerRes_MP1Typedef();
  SLdrTwk_PlayerRes_MP1Typedef(SLdrTwk_PlayerRes_MP1Typedef&& other) = default;
  ~SLdrTwk_PlayerRes_MP1Typedef();
  SLdrTwk_PlayerRes_MP1Typedef& operator=(SLdrTwk_PlayerRes_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_PlayerRes_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_PlayerRes_MP1Typedef& from, SLdrTwk_PlayerRes_MP1Typedef& to);
  static SLdrTwk_PlayerRes_MP1Typedef MakeCopy(const SLdrTwk_PlayerRes_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_PlayerRes_MP1Typedef, 0x578);
