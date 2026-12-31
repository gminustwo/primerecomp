#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSteering final : SGOComponentProperties {
  uint x8_;
  bool xc_;
  bool xd_;
  bool xe_;

  SLdrSteering();
  SLdrSteering(SLdrSteering&& other) = default;
  ~SLdrSteering() override;
  SLdrSteering& operator=(SLdrSteering&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSteering& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSteering& from, SLdrSteering& to);
  static SLdrSteering MakeCopy(const SLdrSteering& from);
};
CHECK_SIZEOF(SLdrSteering, 0x10);
