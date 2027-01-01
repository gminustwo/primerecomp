#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIntCompareEventCriteria final : STypedefInterfaceProperties {
  ELdrRelationalOperator mRelationalOperator;
  uint xc_;

  SLdrIntCompareEventCriteria();
  SLdrIntCompareEventCriteria(SLdrIntCompareEventCriteria&& other) = default;
  ~SLdrIntCompareEventCriteria() override;
  SLdrIntCompareEventCriteria& operator=(SLdrIntCompareEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrIntCompareEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIntCompareEventCriteria& from, SLdrIntCompareEventCriteria& to);
  static SLdrIntCompareEventCriteria MakeCopy(const SLdrIntCompareEventCriteria& from);
};
CHECK_SIZEOF(SLdrIntCompareEventCriteria, 0x10);
