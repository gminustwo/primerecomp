#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameControls.hpp"

struct SLdrGameControlsContainer final {
  TSLdrVector< SLdrGameControls > x0_;
  TSLdrVector< CDataEnumValue > x28_;

  SLdrGameControlsContainer();
  SLdrGameControlsContainer(SLdrGameControlsContainer&& other) = default;
  ~SLdrGameControlsContainer();
  SLdrGameControlsContainer& operator=(SLdrGameControlsContainer&& other) = default;

  static void Load(SLdrGameControlsContainer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameControlsContainer& from, SLdrGameControlsContainer& to);
  static SLdrGameControlsContainer MakeCopy(const SLdrGameControlsContainer& from);
};
CHECK_SIZEOF(SLdrGameControlsContainer, 0x50);
