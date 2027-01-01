#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrResetObject final : SGOComponentProperties {
  SLdrResetObject();
  SLdrResetObject(SLdrResetObject&& other) = default;
  ~SLdrResetObject() override;
  SLdrResetObject& operator=(SLdrResetObject&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrResetObject& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrResetObject& from, SLdrResetObject& to);
  static SLdrResetObject MakeCopy(const SLdrResetObject& from);
};
CHECK_SIZEOF(SLdrResetObject, 0x8);
