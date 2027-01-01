#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAcousticBounds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioEffectSettings.hpp"

struct SLdrVoiceEffect final : SGOComponentProperties {
  SLdrAcousticBounds mAcousticBounds;
  TSLdrVector< SLdrAudioEffectSettings > x18_;
  CMayaSpline x40_;
  CMayaSpline x78_;
  float xb0_;
  ELdrBoundsSplineType mBoundsSplineType;
  ELdrVoiceSpatialParameter mVoiceSpatialParameter;
  bool xbc_;
  bool xbd_;
  bool xbe_;
  bool xbf_;

  SLdrVoiceEffect();
  SLdrVoiceEffect(SLdrVoiceEffect&& other) = default;
  ~SLdrVoiceEffect() override;
  SLdrVoiceEffect& operator=(SLdrVoiceEffect&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVoiceEffect& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVoiceEffect& from, SLdrVoiceEffect& to);
  static SLdrVoiceEffect MakeCopy(const SLdrVoiceEffect& from);
};
CHECK_SIZEOF(SLdrVoiceEffect, 0xc0);
