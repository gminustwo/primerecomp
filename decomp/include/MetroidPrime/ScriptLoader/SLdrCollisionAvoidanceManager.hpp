#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCollisionAvoidanceManager final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  ELdrOptimizationVelocityType mOptimizationVelocityType;

  SLdrCollisionAvoidanceManager();
  SLdrCollisionAvoidanceManager(SLdrCollisionAvoidanceManager&& other) = default;
  ~SLdrCollisionAvoidanceManager() override;
  SLdrCollisionAvoidanceManager& operator=(SLdrCollisionAvoidanceManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCollisionAvoidanceManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionAvoidanceManager& from, SLdrCollisionAvoidanceManager& to);
  static SLdrCollisionAvoidanceManager MakeCopy(const SLdrCollisionAvoidanceManager& from);
};
CHECK_SIZEOF(SLdrCollisionAvoidanceManager, 0x20);
