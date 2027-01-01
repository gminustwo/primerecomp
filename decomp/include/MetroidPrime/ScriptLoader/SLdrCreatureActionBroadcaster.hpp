#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureActionBroadcaster final : SGOComponentProperties {
  SLdrCreatureActionBroadcaster();
  SLdrCreatureActionBroadcaster(SLdrCreatureActionBroadcaster&& other) = default;
  ~SLdrCreatureActionBroadcaster() override;
  SLdrCreatureActionBroadcaster& operator=(SLdrCreatureActionBroadcaster&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureActionBroadcaster& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionBroadcaster& from, SLdrCreatureActionBroadcaster& to);
  static SLdrCreatureActionBroadcaster MakeCopy(const SLdrCreatureActionBroadcaster& from);
};
CHECK_SIZEOF(SLdrCreatureActionBroadcaster, 0x8);
