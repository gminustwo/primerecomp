#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioSamplerProxy final : SGOComponentProperties {
  uint x8_;
  uint xc_;
  uint x10_;
  uint x14_;
  ELdrAudioSamplerPositionSource mAudioSamplerPositionSource;
  bool x1c_;

  SLdrAudioSamplerProxy();
  SLdrAudioSamplerProxy(SLdrAudioSamplerProxy&& other) = default;
  ~SLdrAudioSamplerProxy() override;
  SLdrAudioSamplerProxy& operator=(SLdrAudioSamplerProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioSamplerProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioSamplerProxy& from, SLdrAudioSamplerProxy& to);
  static SLdrAudioSamplerProxy MakeCopy(const SLdrAudioSamplerProxy& from);
};
CHECK_SIZEOF(SLdrAudioSamplerProxy, 0x20);
