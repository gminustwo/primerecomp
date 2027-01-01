#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerSpawnPoint_InputMacroRelay final : SGOComponentProperties {
  SLdrPlayerSpawnPoint_InputMacroRelay();
  SLdrPlayerSpawnPoint_InputMacroRelay(SLdrPlayerSpawnPoint_InputMacroRelay&& other) = default;
  ~SLdrPlayerSpawnPoint_InputMacroRelay() override;
  SLdrPlayerSpawnPoint_InputMacroRelay& operator=(SLdrPlayerSpawnPoint_InputMacroRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerSpawnPoint_InputMacroRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerSpawnPoint_InputMacroRelay& from, SLdrPlayerSpawnPoint_InputMacroRelay& to);
  static SLdrPlayerSpawnPoint_InputMacroRelay MakeCopy(const SLdrPlayerSpawnPoint_InputMacroRelay& from);
};
CHECK_SIZEOF(SLdrPlayerSpawnPoint_InputMacroRelay, 0x8);
