#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandDisabler final : SGOComponentProperties {
  CDataEnumBitField x8_;
  bool x70_;
  bool x71_;

  SLdrControlCommandDisabler();
  SLdrControlCommandDisabler(SLdrControlCommandDisabler&& other) = default;
  ~SLdrControlCommandDisabler() override;
  SLdrControlCommandDisabler& operator=(SLdrControlCommandDisabler&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandDisabler& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandDisabler& from, SLdrControlCommandDisabler& to);
  static SLdrControlCommandDisabler MakeCopy(const SLdrControlCommandDisabler& from);
};
CHECK_SIZEOF(SLdrControlCommandDisabler, 0x78);
