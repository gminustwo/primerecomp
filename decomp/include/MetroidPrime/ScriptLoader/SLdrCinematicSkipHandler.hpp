#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCinematicSkipHandler final : SGOComponentProperties {
  uint x8_;
  float xc_;
  bool x10_;
  bool x11_;

  SLdrCinematicSkipHandler();
  SLdrCinematicSkipHandler(SLdrCinematicSkipHandler&& other) = default;
  ~SLdrCinematicSkipHandler() override;
  SLdrCinematicSkipHandler& operator=(SLdrCinematicSkipHandler&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCinematicSkipHandler& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCinematicSkipHandler& from, SLdrCinematicSkipHandler& to);
  static SLdrCinematicSkipHandler MakeCopy(const SLdrCinematicSkipHandler& from);
};
CHECK_SIZEOF(SLdrCinematicSkipHandler, 0x18);
