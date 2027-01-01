#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFootprintData.hpp"

struct SLdrFootprint final : SGOComponentProperties {
  TSLdrVector< SLdrFootprintData > x8_;
  CVector3f x30_;

  SLdrFootprint();
  SLdrFootprint(SLdrFootprint&& other) = default;
  ~SLdrFootprint() override;
  SLdrFootprint& operator=(SLdrFootprint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFootprint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFootprint& from, SLdrFootprint& to);
  static SLdrFootprint MakeCopy(const SLdrFootprint& from);
};
CHECK_SIZEOF(SLdrFootprint, 0x40);
