#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCinematicMP1 final : SGOComponentProperties {
  SLdrCinematicMP1();
  SLdrCinematicMP1(SLdrCinematicMP1&& other) = default;
  ~SLdrCinematicMP1() override;
  SLdrCinematicMP1& operator=(SLdrCinematicMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCinematicMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCinematicMP1& from, SLdrCinematicMP1& to);
  static SLdrCinematicMP1 MakeCopy(const SLdrCinematicMP1& from);
};
CHECK_SIZEOF(SLdrCinematicMP1, 0x8);
