#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimerMP1 final : SGOComponentProperties {
  float mStartTime;
  float mMaxRandDelay;
  bool mLoop;
  bool mAutoStart;
  bool x12_;

  SLdrTimerMP1();
  SLdrTimerMP1(SLdrTimerMP1&& other) = default;
  ~SLdrTimerMP1() override;
  SLdrTimerMP1& operator=(SLdrTimerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimerMP1& from, SLdrTimerMP1& to);
  static SLdrTimerMP1 MakeCopy(const SLdrTimerMP1& from);
};
CHECK_SIZEOF(SLdrTimerMP1, 0x18);
