#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRetronomeDriver final : SGOComponentProperties {
  TSLdrVector< int > x8_;
  int x30_;
  uint x34_;
  uint x38_;
  uint x3c_;
  bool x40_;

  SLdrRetronomeDriver();
  SLdrRetronomeDriver(SLdrRetronomeDriver&& other) = default;
  ~SLdrRetronomeDriver() override;
  SLdrRetronomeDriver& operator=(SLdrRetronomeDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRetronomeDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRetronomeDriver& from, SLdrRetronomeDriver& to);
  static SLdrRetronomeDriver MakeCopy(const SLdrRetronomeDriver& from);
};
CHECK_SIZEOF(SLdrRetronomeDriver, 0x48);
