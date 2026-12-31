#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLiquidVolumeData.hpp"

struct SLdrLiquidVolume final : SGOComponentProperties {
  SLdrLiquidVolumeData mLiquidVolumeData;

  SLdrLiquidVolume();
  SLdrLiquidVolume(SLdrLiquidVolume&& other) = default;
  ~SLdrLiquidVolume() override;
  SLdrLiquidVolume& operator=(SLdrLiquidVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLiquidVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLiquidVolume& from, SLdrLiquidVolume& to);
  static SLdrLiquidVolume MakeCopy(const SLdrLiquidVolume& from);
};
CHECK_SIZEOF(SLdrLiquidVolume, 0x90);
