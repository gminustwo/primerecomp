#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerEventListener final : SGOComponentProperties {
  SLdrPlayerEventListener();
  SLdrPlayerEventListener(SLdrPlayerEventListener&& other) = default;
  ~SLdrPlayerEventListener() override;
  SLdrPlayerEventListener& operator=(SLdrPlayerEventListener&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerEventListener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerEventListener& from, SLdrPlayerEventListener& to);
  static SLdrPlayerEventListener MakeCopy(const SLdrPlayerEventListener& from);
};
CHECK_SIZEOF(SLdrPlayerEventListener, 0x8);
