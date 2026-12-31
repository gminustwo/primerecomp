#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSkinSwap final : SGOComponentProperties {
  TSLdrVector< rstl::string > x8_;

  SLdrSkinSwap();
  SLdrSkinSwap(SLdrSkinSwap&& other) = default;
  ~SLdrSkinSwap() override;
  SLdrSkinSwap& operator=(SLdrSkinSwap&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSkinSwap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSkinSwap& from, SLdrSkinSwap& to);
  static SLdrSkinSwap MakeCopy(const SLdrSkinSwap& from);
};
CHECK_SIZEOF(SLdrSkinSwap, 0x30);
