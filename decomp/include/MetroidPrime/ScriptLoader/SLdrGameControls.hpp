#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommandImageMapping.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandMapping.hpp"

struct SLdrGameControls final {
  CDataEnumValue x0_;
  TSLdrVector< CDataEnumValue > x8_;
  TSLdrVector< SLdrControlCommandMapping > x30_;
  TSLdrVector< SLdrCommandImageMapping > x58_;
  bool x80_;
  bool x81_;

  SLdrGameControls();
  SLdrGameControls(SLdrGameControls&& other) = default;
  ~SLdrGameControls();
  SLdrGameControls& operator=(SLdrGameControls&& other) = default;

  static void Load(SLdrGameControls& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameControls& from, SLdrGameControls& to);
  static SLdrGameControls MakeCopy(const SLdrGameControls& from);
};
CHECK_SIZEOF(SLdrGameControls, 0x88);
