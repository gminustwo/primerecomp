#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedOcclusionVolumeMP1 final : SGOComponentProperties {
  SLdrScriptedOcclusionVolumeMP1();
  SLdrScriptedOcclusionVolumeMP1(SLdrScriptedOcclusionVolumeMP1&& other) = default;
  ~SLdrScriptedOcclusionVolumeMP1() override;
  SLdrScriptedOcclusionVolumeMP1& operator=(SLdrScriptedOcclusionVolumeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScriptedOcclusionVolumeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedOcclusionVolumeMP1& from, SLdrScriptedOcclusionVolumeMP1& to);
  static SLdrScriptedOcclusionVolumeMP1 MakeCopy(const SLdrScriptedOcclusionVolumeMP1& from);
};
CHECK_SIZEOF(SLdrScriptedOcclusionVolumeMP1, 0x8);
