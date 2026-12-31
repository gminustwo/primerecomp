#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGenericAimTarget final : SGOComponentProperties {
  CVector3f x8_;

  SLdrGenericAimTarget();
  SLdrGenericAimTarget(SLdrGenericAimTarget&& other) = default;
  ~SLdrGenericAimTarget() override;
  SLdrGenericAimTarget& operator=(SLdrGenericAimTarget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGenericAimTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGenericAimTarget& from, SLdrGenericAimTarget& to);
  static SLdrGenericAimTarget MakeCopy(const SLdrGenericAimTarget& from);
};
CHECK_SIZEOF(SLdrGenericAimTarget, 0x18);
