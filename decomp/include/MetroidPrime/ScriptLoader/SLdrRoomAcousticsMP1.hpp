#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRoomAcousticsMP1 final : SGOComponentProperties {
  int mVolScale;
  float mRevHiColoration;
  float mRevHiMix;
  float mRevHiTime;
  float mRevHiDamping;
  float mRevHiPreDelay;
  float mRevHiCrosstalk;
  float mBaseDelay;
  float mVariation;
  float mPeriod;
  float mRevStdColoration;
  float mRevStdMix;
  float mRevStdTime;
  float mRevStdDamping;
  float mRevStdPreDelay;
  int mDelayL;
  int mDelayR;
  int mDelayS;
  int mFeedbackL;
  int mFeedbackR;
  int mFeedbackS;
  int mOutputL;
  int mOutputR;
  int mOutputS;
  bool mRevHi;
  bool mRevHiDis;
  bool mChorus;
  bool mRevStd;
  bool mRevStdDis;
  bool mDelay;

  SLdrRoomAcousticsMP1();
  SLdrRoomAcousticsMP1(SLdrRoomAcousticsMP1&& other) = default;
  ~SLdrRoomAcousticsMP1() override;
  SLdrRoomAcousticsMP1& operator=(SLdrRoomAcousticsMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRoomAcousticsMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRoomAcousticsMP1& from, SLdrRoomAcousticsMP1& to);
  static SLdrRoomAcousticsMP1 MakeCopy(const SLdrRoomAcousticsMP1& from);
};
CHECK_SIZEOF(SLdrRoomAcousticsMP1, 0x70);
