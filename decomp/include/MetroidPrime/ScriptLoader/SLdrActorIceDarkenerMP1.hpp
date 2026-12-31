#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorIceDarkenerMP1 final : SGOComponentProperties {
  float x8_;
  bool xc_;

  SLdrActorIceDarkenerMP1();
  SLdrActorIceDarkenerMP1(SLdrActorIceDarkenerMP1&& other) = default;
  ~SLdrActorIceDarkenerMP1() override;
  SLdrActorIceDarkenerMP1& operator=(SLdrActorIceDarkenerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorIceDarkenerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorIceDarkenerMP1& from, SLdrActorIceDarkenerMP1& to);
  static SLdrActorIceDarkenerMP1 MakeCopy(const SLdrActorIceDarkenerMP1& from);
};
CHECK_SIZEOF(SLdrActorIceDarkenerMP1, 0x10);
