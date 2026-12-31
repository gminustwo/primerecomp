#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraMP1 final : SGOComponentProperties {
  float mShotDuration;
  float mFov;
  float mNearPlane;
  float mFarPlane;
  bool x18_;
  bool x19_;
  bool x1a_;
  bool x1b_;
  bool x1c_;
  bool x1d_;
  bool x1e_;
  bool x1f_;
  bool x20_;
  bool x21_;
  bool x22_;

  SLdrCameraMP1();
  SLdrCameraMP1(SLdrCameraMP1&& other) = default;
  ~SLdrCameraMP1() override;
  SLdrCameraMP1& operator=(SLdrCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraMP1& from, SLdrCameraMP1& to);
  static SLdrCameraMP1 MakeCopy(const SLdrCameraMP1& from);
};
CHECK_SIZEOF(SLdrCameraMP1, 0x28);
