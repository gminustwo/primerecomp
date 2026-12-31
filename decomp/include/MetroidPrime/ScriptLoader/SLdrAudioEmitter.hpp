#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioEmitter final : SGOComponentProperties {
  uint x8_;
  bool xc_;

  SLdrAudioEmitter();
  SLdrAudioEmitter(SLdrAudioEmitter&& other) = default;
  ~SLdrAudioEmitter() override;
  SLdrAudioEmitter& operator=(SLdrAudioEmitter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioEmitter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioEmitter& from, SLdrAudioEmitter& to);
  static SLdrAudioEmitter MakeCopy(const SLdrAudioEmitter& from);
};
CHECK_SIZEOF(SLdrAudioEmitter, 0x10);
