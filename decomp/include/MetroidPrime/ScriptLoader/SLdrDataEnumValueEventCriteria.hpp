#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDataEnumValueEventCriteria final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrDataEnumValueEventCriteria();
  SLdrDataEnumValueEventCriteria(SLdrDataEnumValueEventCriteria&& other) = default;
  ~SLdrDataEnumValueEventCriteria() override;
  SLdrDataEnumValueEventCriteria& operator=(SLdrDataEnumValueEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDataEnumValueEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDataEnumValueEventCriteria& from, SLdrDataEnumValueEventCriteria& to);
  static SLdrDataEnumValueEventCriteria MakeCopy(const SLdrDataEnumValueEventCriteria& from);
};
CHECK_SIZEOF(SLdrDataEnumValueEventCriteria, 0x10);
