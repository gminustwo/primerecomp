#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFishCloudModifierMP1 final : SGOComponentProperties {
  float mRadius;
  float mPriority;
  bool mIsRepulsor;
  bool mSwirl;

  SLdrFishCloudModifierMP1();
  SLdrFishCloudModifierMP1(SLdrFishCloudModifierMP1&& other) = default;
  ~SLdrFishCloudModifierMP1() override;
  SLdrFishCloudModifierMP1& operator=(SLdrFishCloudModifierMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFishCloudModifierMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFishCloudModifierMP1& from, SLdrFishCloudModifierMP1& to);
  static SLdrFishCloudModifierMP1 MakeCopy(const SLdrFishCloudModifierMP1& from);
};
CHECK_SIZEOF(SLdrFishCloudModifierMP1, 0x18);
