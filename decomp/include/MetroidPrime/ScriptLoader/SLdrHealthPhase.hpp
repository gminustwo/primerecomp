#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHealthPhase final {
  float x0_;

  SLdrHealthPhase();
  SLdrHealthPhase(SLdrHealthPhase&& other) = default;
  ~SLdrHealthPhase();
  SLdrHealthPhase& operator=(SLdrHealthPhase&& other) = default;

  static void Load(SLdrHealthPhase& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHealthPhase& from, SLdrHealthPhase& to);
  static SLdrHealthPhase MakeCopy(const SLdrHealthPhase& from);
};
CHECK_SIZEOF(SLdrHealthPhase, 0x4);
