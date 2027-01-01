#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags5_MP1Typedef.hpp"

struct SLdrPathCameraMP1 final : SGOComponentProperties {
  SLdrFlags5_MP1Typedef mFlags;
  float mLengthExtent;
  float mFilterMag;
  float mFilterProportion;
  int mInitPos;
  float mMinEaseDist;
  float mMaxEaseDist;
  float x28_;
  float x2c_;
  bool x30_;

  SLdrPathCameraMP1();
  SLdrPathCameraMP1(SLdrPathCameraMP1&& other) = default;
  ~SLdrPathCameraMP1() override;
  SLdrPathCameraMP1& operator=(SLdrPathCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPathCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathCameraMP1& from, SLdrPathCameraMP1& to);
  static SLdrPathCameraMP1 MakeCopy(const SLdrPathCameraMP1& from);
};
CHECK_SIZEOF(SLdrPathCameraMP1, 0x38);
