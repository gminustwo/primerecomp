#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureSniperBehavior final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  bool x2c_;

  SLdrCreatureSniperBehavior();
  SLdrCreatureSniperBehavior(SLdrCreatureSniperBehavior&& other) = default;
  ~SLdrCreatureSniperBehavior() override;
  SLdrCreatureSniperBehavior& operator=(SLdrCreatureSniperBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureSniperBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureSniperBehavior& from, SLdrCreatureSniperBehavior& to);
  static SLdrCreatureSniperBehavior MakeCopy(const SLdrCreatureSniperBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureSniperBehavior, 0x30);
