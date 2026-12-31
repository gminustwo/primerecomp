#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioBusDriverInteractor final : SGOComponentProperties {
  float x8_;
  bool xc_;

  SLdrAudioBusDriverInteractor();
  SLdrAudioBusDriverInteractor(SLdrAudioBusDriverInteractor&& other) = default;
  ~SLdrAudioBusDriverInteractor() override;
  SLdrAudioBusDriverInteractor& operator=(SLdrAudioBusDriverInteractor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioBusDriverInteractor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusDriverInteractor& from, SLdrAudioBusDriverInteractor& to);
  static SLdrAudioBusDriverInteractor MakeCopy(const SLdrAudioBusDriverInteractor& from);
};
CHECK_SIZEOF(SLdrAudioBusDriverInteractor, 0x10);
