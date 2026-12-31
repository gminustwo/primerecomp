#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUISlider final : SGOComponentProperties {
  CDataEnumValue x8_;
  float xc_;

  SLdrUISlider();
  SLdrUISlider(SLdrUISlider&& other) = default;
  ~SLdrUISlider() override;
  SLdrUISlider& operator=(SLdrUISlider&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUISlider& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUISlider& from, SLdrUISlider& to);
  static SLdrUISlider MakeCopy(const SLdrUISlider& from);
};
CHECK_SIZEOF(SLdrUISlider, 0x10);
