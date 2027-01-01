#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrParasiteMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  int mFlavor;
  float mMaxTelegraphReactDist;
  float mAdvanceWpRadius;
  float x30c_;
  float mAlignAngVel;
  float x314_;
  float mStuckTimeThreshold;
  float mCollisionCloseMargin;
  float mParasiteSearchRadius;
  float mParasiteSeparationDist;
  float mParasiteSeparationWeight;
  float mParasiteAlignmentWeight;
  float mParasiteCohesionWeight;
  float mDestinationSeekWeight;
  float mForwardMoveWeight;
  float mPlayerSeparationDist;
  float mPlayerSeparationWeight;
  float mPlayerObstructionMinDist;
  float x348_;
  bool mDisableMove;
  bool x34d_;
  bool x34e_;

  SLdrParasiteMP1();
  SLdrParasiteMP1(SLdrParasiteMP1&& other) = default;
  ~SLdrParasiteMP1() override;
  SLdrParasiteMP1& operator=(SLdrParasiteMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrParasiteMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrParasiteMP1& from, SLdrParasiteMP1& to);
  static SLdrParasiteMP1 MakeCopy(const SLdrParasiteMP1& from);
};
CHECK_SIZEOF(SLdrParasiteMP1, 0x350);
