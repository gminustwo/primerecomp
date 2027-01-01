#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLiquidInhabitant final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrLiquidInhabitant();
  SLdrLiquidInhabitant(SLdrLiquidInhabitant&& other) = default;
  ~SLdrLiquidInhabitant() override;
  SLdrLiquidInhabitant& operator=(SLdrLiquidInhabitant&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLiquidInhabitant& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLiquidInhabitant& from, SLdrLiquidInhabitant& to);
  static SLdrLiquidInhabitant MakeCopy(const SLdrLiquidInhabitant& from);
};
CHECK_SIZEOF(SLdrLiquidInhabitant, 0x10);
