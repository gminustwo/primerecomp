#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCollisionActorMP1 final : SGOComponentProperties {
  SLdrCollisionActorMP1();
  SLdrCollisionActorMP1(SLdrCollisionActorMP1&& other) = default;
  ~SLdrCollisionActorMP1() override;
  SLdrCollisionActorMP1& operator=(SLdrCollisionActorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCollisionActorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionActorMP1& from, SLdrCollisionActorMP1& to);
  static SLdrCollisionActorMP1 MakeCopy(const SLdrCollisionActorMP1& from);
};
CHECK_SIZEOF(SLdrCollisionActorMP1, 0x8);
