#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGroundColliderParameters final {
  float x0_;
  float x4_;
  uint x8_;
  uint xc_;

  SLdrGroundColliderParameters();
  SLdrGroundColliderParameters(SLdrGroundColliderParameters&& other) = default;
  ~SLdrGroundColliderParameters();
  SLdrGroundColliderParameters& operator=(SLdrGroundColliderParameters&& other) = default;

  static void Load(SLdrGroundColliderParameters& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGroundColliderParameters& from, SLdrGroundColliderParameters& to);
  static SLdrGroundColliderParameters MakeCopy(const SLdrGroundColliderParameters& from);
};
CHECK_SIZEOF(SLdrGroundColliderParameters, 0x10);
