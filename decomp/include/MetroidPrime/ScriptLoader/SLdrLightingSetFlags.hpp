#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightingSetFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;
  bool x7_;
  bool x8_;
  bool x9_;
  bool xa_;
  bool xb_;

  SLdrLightingSetFlags();
  SLdrLightingSetFlags(SLdrLightingSetFlags&& other) = default;
  ~SLdrLightingSetFlags();
  SLdrLightingSetFlags& operator=(SLdrLightingSetFlags&& other) = default;

  static void Load(SLdrLightingSetFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightingSetFlags& from, SLdrLightingSetFlags& to);
  static SLdrLightingSetFlags MakeCopy(const SLdrLightingSetFlags& from);
};
CHECK_SIZEOF(SLdrLightingSetFlags, 0xc);
