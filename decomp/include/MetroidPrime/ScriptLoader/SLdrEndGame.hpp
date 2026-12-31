#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEndGame final : SGOComponentProperties {
  SLdrEndGame();
  SLdrEndGame(SLdrEndGame&& other) = default;
  ~SLdrEndGame() override;
  SLdrEndGame& operator=(SLdrEndGame&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEndGame& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEndGame& from, SLdrEndGame& to);
  static SLdrEndGame MakeCopy(const SLdrEndGame& from);
};
CHECK_SIZEOF(SLdrEndGame, 0x8);
