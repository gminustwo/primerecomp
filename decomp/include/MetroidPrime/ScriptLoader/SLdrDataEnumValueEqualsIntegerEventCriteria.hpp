#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDataEnumValueEqualsIntegerEventCriteria final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  uint xc_;

  SLdrDataEnumValueEqualsIntegerEventCriteria();
  SLdrDataEnumValueEqualsIntegerEventCriteria(SLdrDataEnumValueEqualsIntegerEventCriteria&& other) = default;
  ~SLdrDataEnumValueEqualsIntegerEventCriteria() override;
  SLdrDataEnumValueEqualsIntegerEventCriteria& operator=(SLdrDataEnumValueEqualsIntegerEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDataEnumValueEqualsIntegerEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDataEnumValueEqualsIntegerEventCriteria& from, SLdrDataEnumValueEqualsIntegerEventCriteria& to);
  static SLdrDataEnumValueEqualsIntegerEventCriteria MakeCopy(const SLdrDataEnumValueEqualsIntegerEventCriteria& from);
};
CHECK_SIZEOF(SLdrDataEnumValueEqualsIntegerEventCriteria, 0x10);
