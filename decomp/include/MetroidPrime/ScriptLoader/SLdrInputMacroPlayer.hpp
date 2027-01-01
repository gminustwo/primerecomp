#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInputMacroPlayer final : SGOComponentProperties {
  CObjectId x8_;

  SLdrInputMacroPlayer();
  SLdrInputMacroPlayer(SLdrInputMacroPlayer&& other) = default;
  ~SLdrInputMacroPlayer() override;
  SLdrInputMacroPlayer& operator=(SLdrInputMacroPlayer&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrInputMacroPlayer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInputMacroPlayer& from, SLdrInputMacroPlayer& to);
  static SLdrInputMacroPlayer MakeCopy(const SLdrInputMacroPlayer& from);
};
CHECK_SIZEOF(SLdrInputMacroPlayer, 0x18);
