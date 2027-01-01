#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealCompareEventCriteria final : STypedefInterfaceProperties {
  ELdrRelationalOperator mRelationalOperator;
  uint xc_;

  SLdrRealCompareEventCriteria();
  SLdrRealCompareEventCriteria(SLdrRealCompareEventCriteria&& other) = default;
  ~SLdrRealCompareEventCriteria() override;
  SLdrRealCompareEventCriteria& operator=(SLdrRealCompareEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRealCompareEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealCompareEventCriteria& from, SLdrRealCompareEventCriteria& to);
  static SLdrRealCompareEventCriteria MakeCopy(const SLdrRealCompareEventCriteria& from);
};
CHECK_SIZEOF(SLdrRealCompareEventCriteria, 0x10);
