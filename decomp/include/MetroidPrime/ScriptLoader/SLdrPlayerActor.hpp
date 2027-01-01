#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerActor final : SGOComponentProperties {
  bool x8_;
  bool x9_;
  bool xa_;

  SLdrPlayerActor();
  SLdrPlayerActor(SLdrPlayerActor&& other) = default;
  ~SLdrPlayerActor() override;
  SLdrPlayerActor& operator=(SLdrPlayerActor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerActor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerActor& from, SLdrPlayerActor& to);
  static SLdrPlayerActor MakeCopy(const SLdrPlayerActor& from);
};
CHECK_SIZEOF(SLdrPlayerActor, 0x10);
