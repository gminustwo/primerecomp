#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDockDoor final : SGOComponentProperties {
  SLdrDockDoor();
  SLdrDockDoor(SLdrDockDoor&& other) = default;
  ~SLdrDockDoor() override;
  SLdrDockDoor& operator=(SLdrDockDoor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDockDoor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDockDoor& from, SLdrDockDoor& to);
  static SLdrDockDoor MakeCopy(const SLdrDockDoor& from);
};
CHECK_SIZEOF(SLdrDockDoor, 0x8);
