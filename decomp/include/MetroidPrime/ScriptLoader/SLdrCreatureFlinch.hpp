#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageVulnerability.hpp"

struct SLdrCreatureFlinch final : SGOComponentProperties {
  SLdrDamageVulnerability mDamageVulnerability;
  float x80_;
  uint x84_;
  bool x88_;
  bool x89_;
  bool x8a_;
  bool x8b_;

  SLdrCreatureFlinch();
  SLdrCreatureFlinch(SLdrCreatureFlinch&& other) = default;
  ~SLdrCreatureFlinch() override;
  SLdrCreatureFlinch& operator=(SLdrCreatureFlinch&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureFlinch& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureFlinch& from, SLdrCreatureFlinch& to);
  static SLdrCreatureFlinch MakeCopy(const SLdrCreatureFlinch& from);
};
CHECK_SIZEOF(SLdrCreatureFlinch, 0x90);
