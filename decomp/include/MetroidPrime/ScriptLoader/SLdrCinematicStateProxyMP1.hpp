#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCinematicStateProxyMP1 final : SGOComponentProperties {
  SLdrCinematicStateProxyMP1();
  SLdrCinematicStateProxyMP1(SLdrCinematicStateProxyMP1&& other) = default;
  ~SLdrCinematicStateProxyMP1() override;
  SLdrCinematicStateProxyMP1& operator=(SLdrCinematicStateProxyMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCinematicStateProxyMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCinematicStateProxyMP1& from, SLdrCinematicStateProxyMP1& to);
  static SLdrCinematicStateProxyMP1 MakeCopy(const SLdrCinematicStateProxyMP1& from);
};
CHECK_SIZEOF(SLdrCinematicStateProxyMP1, 0x8);
