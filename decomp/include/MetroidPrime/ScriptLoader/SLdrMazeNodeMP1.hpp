#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrMazeNodeMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mActorPos;
  SLdrVector_MP1Typedef mTriggerPos;
  SLdrVector_MP1Typedef mEffectPos;
  int mCol;
  int mRow;
  int mSide;
  int x38_;

  SLdrMazeNodeMP1();
  SLdrMazeNodeMP1(SLdrMazeNodeMP1&& other) = default;
  ~SLdrMazeNodeMP1() override;
  SLdrMazeNodeMP1& operator=(SLdrMazeNodeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMazeNodeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMazeNodeMP1& from, SLdrMazeNodeMP1& to);
  static SLdrMazeNodeMP1 MakeCopy(const SLdrMazeNodeMP1& from);
};
CHECK_SIZEOF(SLdrMazeNodeMP1, 0x40);
