#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrChainLightning final : SGOComponentProperties {
  SLdrDamageInfo mDamageInfo;
  SLdrMinMaxDouble mMinMaxDouble;
  float xf0_;
  int xf4_;
  float xf8_;

  SLdrChainLightning();
  SLdrChainLightning(SLdrChainLightning&& other) = default;
  ~SLdrChainLightning() override;
  SLdrChainLightning& operator=(SLdrChainLightning&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrChainLightning& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChainLightning& from, SLdrChainLightning& to);
  static SLdrChainLightning MakeCopy(const SLdrChainLightning& from);
};
CHECK_SIZEOF(SLdrChainLightning, 0x100);
