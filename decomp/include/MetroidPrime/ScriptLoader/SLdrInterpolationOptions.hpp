#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInterpolationOptions final {
  float x0_;
  float x4_;
  bool x8_;
  bool x9_;
  bool xa_;
  bool xb_;
  bool xc_;
  bool xd_;
  bool xe_;
  bool xf_;

  SLdrInterpolationOptions();
  SLdrInterpolationOptions(SLdrInterpolationOptions&& other) = default;
  ~SLdrInterpolationOptions();
  SLdrInterpolationOptions& operator=(SLdrInterpolationOptions&& other) = default;

  static void Load(SLdrInterpolationOptions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInterpolationOptions& from, SLdrInterpolationOptions& to);
  static SLdrInterpolationOptions MakeCopy(const SLdrInterpolationOptions& from);
};
CHECK_SIZEOF(SLdrInterpolationOptions, 0x10);
