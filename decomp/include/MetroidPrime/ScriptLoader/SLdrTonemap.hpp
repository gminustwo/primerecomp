#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTonemap final : SGOComponentProperties {
  int x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;

  SLdrTonemap();
  SLdrTonemap(SLdrTonemap&& other) = default;
  ~SLdrTonemap() override;
  SLdrTonemap& operator=(SLdrTonemap&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTonemap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTonemap& from, SLdrTonemap& to);
  static SLdrTonemap MakeCopy(const SLdrTonemap& from);
};
CHECK_SIZEOF(SLdrTonemap, 0x20);
