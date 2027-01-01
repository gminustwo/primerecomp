#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureGrabTarget final : SGOComponentProperties {
  CDataEnumBitField x8_;
  rstl::string x70_;

  SLdrCreatureGrabTarget();
  SLdrCreatureGrabTarget(SLdrCreatureGrabTarget&& other) = default;
  ~SLdrCreatureGrabTarget() override;
  SLdrCreatureGrabTarget& operator=(SLdrCreatureGrabTarget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureGrabTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureGrabTarget& from, SLdrCreatureGrabTarget& to);
  static SLdrCreatureGrabTarget MakeCopy(const SLdrCreatureGrabTarget& from);
};
CHECK_SIZEOF(SLdrCreatureGrabTarget, 0x88);
