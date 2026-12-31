#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlSchemeAccessor final : SGOComponentProperties {
  SLdrControlSchemeAccessor();
  SLdrControlSchemeAccessor(SLdrControlSchemeAccessor&& other) = default;
  ~SLdrControlSchemeAccessor() override;
  SLdrControlSchemeAccessor& operator=(SLdrControlSchemeAccessor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlSchemeAccessor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlSchemeAccessor& from, SLdrControlSchemeAccessor& to);
  static SLdrControlSchemeAccessor MakeCopy(const SLdrControlSchemeAccessor& from);
};
CHECK_SIZEOF(SLdrControlSchemeAccessor, 0x8);
