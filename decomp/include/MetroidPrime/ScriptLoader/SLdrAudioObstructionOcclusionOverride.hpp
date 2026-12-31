#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioObstructionOcclusionOverride final : SGOComponentProperties {
  bool x8_;
  bool x9_;

  SLdrAudioObstructionOcclusionOverride();
  SLdrAudioObstructionOcclusionOverride(SLdrAudioObstructionOcclusionOverride&& other) = default;
  ~SLdrAudioObstructionOcclusionOverride() override;
  SLdrAudioObstructionOcclusionOverride& operator=(SLdrAudioObstructionOcclusionOverride&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioObstructionOcclusionOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioObstructionOcclusionOverride& from, SLdrAudioObstructionOcclusionOverride& to);
  static SLdrAudioObstructionOcclusionOverride MakeCopy(const SLdrAudioObstructionOcclusionOverride& from);
};
CHECK_SIZEOF(SLdrAudioObstructionOcclusionOverride, 0x10);
