#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreaturePositioningManager final : SGOComponentProperties {
  SLdrCreaturePositioningManager();
  SLdrCreaturePositioningManager(SLdrCreaturePositioningManager&& other) = default;
  ~SLdrCreaturePositioningManager() override;
  SLdrCreaturePositioningManager& operator=(SLdrCreaturePositioningManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreaturePositioningManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositioningManager& from, SLdrCreaturePositioningManager& to);
  static SLdrCreaturePositioningManager MakeCopy(const SLdrCreaturePositioningManager& from);
};
CHECK_SIZEOF(SLdrCreaturePositioningManager, 0x8);
