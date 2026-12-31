#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAddActorEntityFlag final : SGOComponentProperties {
  SLdrAddActorEntityFlag();
  SLdrAddActorEntityFlag(SLdrAddActorEntityFlag&& other) = default;
  ~SLdrAddActorEntityFlag() override;
  SLdrAddActorEntityFlag& operator=(SLdrAddActorEntityFlag&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAddActorEntityFlag& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAddActorEntityFlag& from, SLdrAddActorEntityFlag& to);
  static SLdrAddActorEntityFlag MakeCopy(const SLdrAddActorEntityFlag& from);
};
CHECK_SIZEOF(SLdrAddActorEntityFlag, 0x8);
