#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBallCameraMP1 final : SGOComponentProperties {
  SLdrBallCameraMP1();
  SLdrBallCameraMP1(SLdrBallCameraMP1&& other) = default;
  ~SLdrBallCameraMP1() override;
  SLdrBallCameraMP1& operator=(SLdrBallCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBallCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBallCameraMP1& from, SLdrBallCameraMP1& to);
  static SLdrBallCameraMP1 MakeCopy(const SLdrBallCameraMP1& from);
};
CHECK_SIZEOF(SLdrBallCameraMP1, 0x8);
