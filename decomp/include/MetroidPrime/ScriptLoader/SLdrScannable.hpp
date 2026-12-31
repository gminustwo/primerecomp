#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScannable final : SGOComponentProperties {
  rstl::string x8_;
  float x20_;

  SLdrScannable();
  SLdrScannable(SLdrScannable&& other) = default;
  ~SLdrScannable() override;
  SLdrScannable& operator=(SLdrScannable&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScannable& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScannable& from, SLdrScannable& to);
  static SLdrScannable MakeCopy(const SLdrScannable& from);
};
CHECK_SIZEOF(SLdrScannable, 0x28);
