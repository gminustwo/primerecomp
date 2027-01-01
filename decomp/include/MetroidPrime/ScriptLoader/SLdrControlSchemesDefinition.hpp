#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameControlsContainer.hpp"

struct SLdrControlSchemesDefinition final : SGOComponentProperties {
  SLdrGameControlsContainer mGameControlsContainer;
  uint x58_;

  SLdrControlSchemesDefinition();
  SLdrControlSchemesDefinition(SLdrControlSchemesDefinition&& other) = default;
  ~SLdrControlSchemesDefinition() override;
  SLdrControlSchemesDefinition& operator=(SLdrControlSchemesDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlSchemesDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlSchemesDefinition& from, SLdrControlSchemesDefinition& to);
  static SLdrControlSchemesDefinition MakeCopy(const SLdrControlSchemesDefinition& from);
};
CHECK_SIZEOF(SLdrControlSchemesDefinition, 0x60);
