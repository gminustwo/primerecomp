#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRumbleSensoryDefinition final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  CMayaSpline x78_;
  CMayaSpline xb0_;
  float xe8_;
  float xec_;
  float xf0_;

  SLdrRumbleSensoryDefinition();
  SLdrRumbleSensoryDefinition(SLdrRumbleSensoryDefinition&& other) = default;
  ~SLdrRumbleSensoryDefinition() override;
  SLdrRumbleSensoryDefinition& operator=(SLdrRumbleSensoryDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRumbleSensoryDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRumbleSensoryDefinition& from, SLdrRumbleSensoryDefinition& to);
  static SLdrRumbleSensoryDefinition MakeCopy(const SLdrRumbleSensoryDefinition& from);
};
CHECK_SIZEOF(SLdrRumbleSensoryDefinition, 0xf8);
