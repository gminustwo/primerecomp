#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraBehaviorData.hpp"

struct SLdrAnimatedCameraMP1 final : SGOComponentProperties {
  rstl::rc_ptr< SLdrAnimatedCameraBehaviorData > x8_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  bool x28_;
  bool x29_;
  bool x2a_;

  SLdrAnimatedCameraMP1();
  SLdrAnimatedCameraMP1(SLdrAnimatedCameraMP1&& other) = default;
  ~SLdrAnimatedCameraMP1() override;
  SLdrAnimatedCameraMP1& operator=(SLdrAnimatedCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimatedCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimatedCameraMP1& from, SLdrAnimatedCameraMP1& to);
  static SLdrAnimatedCameraMP1 MakeCopy(const SLdrAnimatedCameraMP1& from);
};
CHECK_SIZEOF(SLdrAnimatedCameraMP1, 0x30);
