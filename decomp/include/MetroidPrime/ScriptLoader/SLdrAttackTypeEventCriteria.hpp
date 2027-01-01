#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAttackTypeEventCriteria final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrAttackTypeEventCriteria();
  SLdrAttackTypeEventCriteria(SLdrAttackTypeEventCriteria&& other) = default;
  ~SLdrAttackTypeEventCriteria() override;
  SLdrAttackTypeEventCriteria& operator=(SLdrAttackTypeEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrAttackTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAttackTypeEventCriteria& from, SLdrAttackTypeEventCriteria& to);
  static SLdrAttackTypeEventCriteria MakeCopy(const SLdrAttackTypeEventCriteria& from);
};
CHECK_SIZEOF(SLdrAttackTypeEventCriteria, 0x10);
