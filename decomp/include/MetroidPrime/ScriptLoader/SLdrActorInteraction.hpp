#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorInteraction final : SGOComponentProperties {
  SLdrActorInteraction();
  SLdrActorInteraction(SLdrActorInteraction&& other) = default;
  ~SLdrActorInteraction() override;
  SLdrActorInteraction& operator=(SLdrActorInteraction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorInteraction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorInteraction& from, SLdrActorInteraction& to);
  static SLdrActorInteraction MakeCopy(const SLdrActorInteraction& from);
};
CHECK_SIZEOF(SLdrActorInteraction, 0x8);
