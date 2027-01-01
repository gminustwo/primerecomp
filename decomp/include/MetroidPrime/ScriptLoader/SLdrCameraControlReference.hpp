#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraControlReference final {
  float x0_;
  bool x4_;
  bool x5_;

  SLdrCameraControlReference();
  SLdrCameraControlReference(SLdrCameraControlReference&& other) = default;
  ~SLdrCameraControlReference();
  SLdrCameraControlReference& operator=(SLdrCameraControlReference&& other) = default;

  static void Load(SLdrCameraControlReference& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraControlReference& from, SLdrCameraControlReference& to);
  static SLdrCameraControlReference MakeCopy(const SLdrCameraControlReference& from);
};
CHECK_SIZEOF(SLdrCameraControlReference, 0x8);
