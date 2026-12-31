#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"

struct SLdrProjectedSimpleShadowReceiver final : SGOComponentProperties {
  CObjectId x8_;
  SLdrDepthBiasOverride mDepthBiasOverride;
  bool x1c_;

  SLdrProjectedSimpleShadowReceiver();
  SLdrProjectedSimpleShadowReceiver(SLdrProjectedSimpleShadowReceiver&& other) = default;
  ~SLdrProjectedSimpleShadowReceiver() override;
  SLdrProjectedSimpleShadowReceiver& operator=(SLdrProjectedSimpleShadowReceiver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrProjectedSimpleShadowReceiver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectedSimpleShadowReceiver& from, SLdrProjectedSimpleShadowReceiver& to);
  static SLdrProjectedSimpleShadowReceiver MakeCopy(const SLdrProjectedSimpleShadowReceiver& from);
};
CHECK_SIZEOF(SLdrProjectedSimpleShadowReceiver, 0x20);
