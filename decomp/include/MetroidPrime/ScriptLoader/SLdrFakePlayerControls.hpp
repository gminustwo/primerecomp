#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFakePlayerControls final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;
  float x14_;

  SLdrFakePlayerControls();
  SLdrFakePlayerControls(SLdrFakePlayerControls&& other) = default;
  ~SLdrFakePlayerControls() override;
  SLdrFakePlayerControls& operator=(SLdrFakePlayerControls&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFakePlayerControls& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFakePlayerControls& from, SLdrFakePlayerControls& to);
  static SLdrFakePlayerControls MakeCopy(const SLdrFakePlayerControls& from);
};
CHECK_SIZEOF(SLdrFakePlayerControls, 0x18);
