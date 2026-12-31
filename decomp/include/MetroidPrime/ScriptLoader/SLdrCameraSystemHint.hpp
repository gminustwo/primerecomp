#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrCameraSystemHint final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  CObjectId xc_;
  bool x1c_;

  SLdrCameraSystemHint();
  SLdrCameraSystemHint(SLdrCameraSystemHint&& other) = default;
  ~SLdrCameraSystemHint() override;
  SLdrCameraSystemHint& operator=(SLdrCameraSystemHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraSystemHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraSystemHint& from, SLdrCameraSystemHint& to);
  static SLdrCameraSystemHint MakeCopy(const SLdrCameraSystemHint& from);
};
CHECK_SIZEOF(SLdrCameraSystemHint, 0x20);
