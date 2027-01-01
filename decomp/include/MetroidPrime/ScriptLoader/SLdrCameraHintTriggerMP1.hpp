#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraHintTriggerMP1 final : SGOComponentProperties {
  float x8_;
  bool mDeactivateOnEntered;
  bool mDeactivateOnExited;

  SLdrCameraHintTriggerMP1();
  SLdrCameraHintTriggerMP1(SLdrCameraHintTriggerMP1&& other) = default;
  ~SLdrCameraHintTriggerMP1() override;
  SLdrCameraHintTriggerMP1& operator=(SLdrCameraHintTriggerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraHintTriggerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraHintTriggerMP1& from, SLdrCameraHintTriggerMP1& to);
  static SLdrCameraHintTriggerMP1 MakeCopy(const SLdrCameraHintTriggerMP1& from);
};
CHECK_SIZEOF(SLdrCameraHintTriggerMP1, 0x10);
