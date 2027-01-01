#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLoadUnitController final : SGOComponentProperties {
  TSLdrVector< CGuid > x8_;
  rstl::string x30_;

  SLdrLoadUnitController();
  SLdrLoadUnitController(SLdrLoadUnitController&& other) = default;
  ~SLdrLoadUnitController() override;
  SLdrLoadUnitController& operator=(SLdrLoadUnitController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLoadUnitController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLoadUnitController& from, SLdrLoadUnitController& to);
  static SLdrLoadUnitController MakeCopy(const SLdrLoadUnitController& from);
};
CHECK_SIZEOF(SLdrLoadUnitController, 0x48);
