#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDebugActorMP1 final : SGOComponentProperties {
  CObjectId x8_;

  SLdrDebugActorMP1();
  SLdrDebugActorMP1(SLdrDebugActorMP1&& other) = default;
  ~SLdrDebugActorMP1() override;
  SLdrDebugActorMP1& operator=(SLdrDebugActorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDebugActorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebugActorMP1& from, SLdrDebugActorMP1& to);
  static SLdrDebugActorMP1 MakeCopy(const SLdrDebugActorMP1& from);
};
CHECK_SIZEOF(SLdrDebugActorMP1, 0x18);
