#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioOcclusionVolume final : SGOComponentProperties {
  CMayaSpline mSpline;
  float x40_;
  bool x44_;

  SLdrAudioOcclusionVolume();
  SLdrAudioOcclusionVolume(SLdrAudioOcclusionVolume&& other) = default;
  ~SLdrAudioOcclusionVolume() override;
  SLdrAudioOcclusionVolume& operator=(SLdrAudioOcclusionVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioOcclusionVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioOcclusionVolume& from, SLdrAudioOcclusionVolume& to);
  static SLdrAudioOcclusionVolume MakeCopy(const SLdrAudioOcclusionVolume& from);
};
CHECK_SIZEOF(SLdrAudioOcclusionVolume, 0x48);
