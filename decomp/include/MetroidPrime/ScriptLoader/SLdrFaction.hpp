#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionResponse.hpp"

struct SLdrFaction final : SGOComponentProperties {
  CDataEnumBitField x8_;
  TSLdrVector< SLdrFactionResponse > x70_;

  SLdrFaction();
  SLdrFaction(SLdrFaction&& other) = default;
  ~SLdrFaction() override;
  SLdrFaction& operator=(SLdrFaction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFaction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFaction& from, SLdrFaction& to);
  static SLdrFaction MakeCopy(const SLdrFaction& from);
};
CHECK_SIZEOF(SLdrFaction, 0x98);
