#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureHurlBehavior final : SGOComponentProperties {
  SLdrCreatureHurlBehavior();
  SLdrCreatureHurlBehavior(SLdrCreatureHurlBehavior&& other) = default;
  ~SLdrCreatureHurlBehavior() override;
  SLdrCreatureHurlBehavior& operator=(SLdrCreatureHurlBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureHurlBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureHurlBehavior& from, SLdrCreatureHurlBehavior& to);
  static SLdrCreatureHurlBehavior MakeCopy(const SLdrCreatureHurlBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureHurlBehavior, 0x8);
