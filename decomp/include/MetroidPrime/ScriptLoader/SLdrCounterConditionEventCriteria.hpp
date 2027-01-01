#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCounterConditionEventCriteria final : STypedefInterfaceProperties {
  uint x8_;

  SLdrCounterConditionEventCriteria();
  SLdrCounterConditionEventCriteria(SLdrCounterConditionEventCriteria&& other) = default;
  ~SLdrCounterConditionEventCriteria() override;
  SLdrCounterConditionEventCriteria& operator=(SLdrCounterConditionEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrCounterConditionEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCounterConditionEventCriteria& from, SLdrCounterConditionEventCriteria& to);
  static SLdrCounterConditionEventCriteria MakeCopy(const SLdrCounterConditionEventCriteria& from);
};
CHECK_SIZEOF(SLdrCounterConditionEventCriteria, 0x10);
