#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameOption.hpp"

struct SLdrGameOptionsDefinition final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIGameOption > > x8_;

  SLdrGameOptionsDefinition();
  SLdrGameOptionsDefinition(SLdrGameOptionsDefinition&& other) = default;
  ~SLdrGameOptionsDefinition() override;
  SLdrGameOptionsDefinition& operator=(SLdrGameOptionsDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGameOptionsDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionsDefinition& from, SLdrGameOptionsDefinition& to);
  static SLdrGameOptionsDefinition MakeCopy(const SLdrGameOptionsDefinition& from);
};
CHECK_SIZEOF(SLdrGameOptionsDefinition, 0x30);
