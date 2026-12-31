#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLiquidTypeEventCriteria final : STypedefInterfaceProperties {
  CDataEnumBitField x8_;
  bool x70_;

  SLdrLiquidTypeEventCriteria();
  SLdrLiquidTypeEventCriteria(SLdrLiquidTypeEventCriteria&& other) = default;
  ~SLdrLiquidTypeEventCriteria() override;
  SLdrLiquidTypeEventCriteria& operator=(SLdrLiquidTypeEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrLiquidTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLiquidTypeEventCriteria& from, SLdrLiquidTypeEventCriteria& to);
  static SLdrLiquidTypeEventCriteria MakeCopy(const SLdrLiquidTypeEventCriteria& from);
};
CHECK_SIZEOF(SLdrLiquidTypeEventCriteria, 0x78);
