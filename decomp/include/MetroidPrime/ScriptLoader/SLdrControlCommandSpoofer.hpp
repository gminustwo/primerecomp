#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandSpoof.hpp"

struct SLdrControlCommandSpoofer final : SGOComponentProperties {
  TSLdrVector< SLdrControlCommandSpoof > x8_;
  bool x30_;
  bool x31_;
  bool x32_;
  bool x33_;
  bool x34_;

  SLdrControlCommandSpoofer();
  SLdrControlCommandSpoofer(SLdrControlCommandSpoofer&& other) = default;
  ~SLdrControlCommandSpoofer() override;
  SLdrControlCommandSpoofer& operator=(SLdrControlCommandSpoofer&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandSpoofer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandSpoofer& from, SLdrControlCommandSpoofer& to);
  static SLdrControlCommandSpoofer MakeCopy(const SLdrControlCommandSpoofer& from);
};
CHECK_SIZEOF(SLdrControlCommandSpoofer, 0x38);
