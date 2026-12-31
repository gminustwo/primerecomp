#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraFlags final {
  bool x0_;
  bool x1_;
  bool mIncludePlatformMotion;
  bool x3_;

  SLdrCameraFlags();
  SLdrCameraFlags(SLdrCameraFlags&& other) = default;
  ~SLdrCameraFlags();
  SLdrCameraFlags& operator=(SLdrCameraFlags&& other) = default;

  static void Load(SLdrCameraFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraFlags& from, SLdrCameraFlags& to);
  static SLdrCameraFlags MakeCopy(const SLdrCameraFlags& from);
};
CHECK_SIZEOF(SLdrCameraFlags, 0x4);
