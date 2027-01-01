#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureCollisionAvoidance final : SGOComponentProperties {
  float x8_;
  uint xc_;
  bool x10_;
  bool x11_;

  SLdrCreatureCollisionAvoidance();
  SLdrCreatureCollisionAvoidance(SLdrCreatureCollisionAvoidance&& other) = default;
  ~SLdrCreatureCollisionAvoidance() override;
  SLdrCreatureCollisionAvoidance& operator=(SLdrCreatureCollisionAvoidance&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureCollisionAvoidance& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureCollisionAvoidance& from, SLdrCreatureCollisionAvoidance& to);
  static SLdrCreatureCollisionAvoidance MakeCopy(const SLdrCreatureCollisionAvoidance& from);
};
CHECK_SIZEOF(SLdrCreatureCollisionAvoidance, 0x18);
