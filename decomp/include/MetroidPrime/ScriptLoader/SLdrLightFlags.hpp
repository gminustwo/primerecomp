#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;

  SLdrLightFlags();
  SLdrLightFlags(SLdrLightFlags&& other) = default;
  ~SLdrLightFlags();
  SLdrLightFlags& operator=(SLdrLightFlags&& other) = default;

  static void Load(SLdrLightFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightFlags& from, SLdrLightFlags& to);
  static SLdrLightFlags MakeCopy(const SLdrLightFlags& from);
};
CHECK_SIZEOF(SLdrLightFlags, 0x5);
