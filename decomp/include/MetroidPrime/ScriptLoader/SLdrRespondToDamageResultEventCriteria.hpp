#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRespondToDamageResultEventCriteria final : STypedefInterfaceProperties {
  ELdrDamageResult mDamageResult;
  bool xc_;

  SLdrRespondToDamageResultEventCriteria();
  SLdrRespondToDamageResultEventCriteria(SLdrRespondToDamageResultEventCriteria&& other) = default;
  ~SLdrRespondToDamageResultEventCriteria() override;
  SLdrRespondToDamageResultEventCriteria& operator=(SLdrRespondToDamageResultEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRespondToDamageResultEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRespondToDamageResultEventCriteria& from, SLdrRespondToDamageResultEventCriteria& to);
  static SLdrRespondToDamageResultEventCriteria MakeCopy(const SLdrRespondToDamageResultEventCriteria& from);
};
CHECK_SIZEOF(SLdrRespondToDamageResultEventCriteria, 0x10);
