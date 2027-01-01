#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"

struct SLdrTriggerProgressionPhase final {
  SLdrConvergence mConvergence;
  CMayaSpline mSpline;
  uint x68_;
  bool x6c_;
  bool x6d_;
  bool x6e_;

  SLdrTriggerProgressionPhase();
  SLdrTriggerProgressionPhase(SLdrTriggerProgressionPhase&& other) = default;
  ~SLdrTriggerProgressionPhase();
  SLdrTriggerProgressionPhase& operator=(SLdrTriggerProgressionPhase&& other) = default;

  static void Load(SLdrTriggerProgressionPhase& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerProgressionPhase& from, SLdrTriggerProgressionPhase& to);
  static SLdrTriggerProgressionPhase MakeCopy(const SLdrTriggerProgressionPhase& from);
};
CHECK_SIZEOF(SLdrTriggerProgressionPhase, 0x70);
