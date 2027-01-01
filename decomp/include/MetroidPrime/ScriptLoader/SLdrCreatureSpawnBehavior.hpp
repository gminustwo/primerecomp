#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrCreatureSpawnBehavior final : SGOComponentProperties {
  SLdrMinMaxDouble mMinMaxDouble;
  uint x10_;
  float mInitialDelay;
  float mInitialDelayVariance;
  float mJumpHeight;
  bool x20_;
  bool x21_;
  bool x22_;
  bool x23_;

  SLdrCreatureSpawnBehavior();
  SLdrCreatureSpawnBehavior(SLdrCreatureSpawnBehavior&& other) = default;
  ~SLdrCreatureSpawnBehavior() override;
  SLdrCreatureSpawnBehavior& operator=(SLdrCreatureSpawnBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureSpawnBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureSpawnBehavior& from, SLdrCreatureSpawnBehavior& to);
  static SLdrCreatureSpawnBehavior MakeCopy(const SLdrCreatureSpawnBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureSpawnBehavior, 0x28);
