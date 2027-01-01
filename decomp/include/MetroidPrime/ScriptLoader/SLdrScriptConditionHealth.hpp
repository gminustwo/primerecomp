#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

class CScriptConditionHealth;

struct SLdrScriptConditionHealth final : SLdrIScriptCondition {
  ELdrRelationalOperator mRelationalOperator;
  float mValue;
  bool mIsFraction;

  SLdrScriptConditionHealth();
  SLdrScriptConditionHealth(SLdrScriptConditionHealth&& other) = default;
  ~SLdrScriptConditionHealth() override;
  SLdrScriptConditionHealth& operator=(SLdrScriptConditionHealth&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionHealth > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionHealth >& self) const;

  static void Load(SLdrScriptConditionHealth& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionHealth& from, SLdrScriptConditionHealth& to);
  static SLdrScriptConditionHealth MakeCopy(const SLdrScriptConditionHealth& from);
};
CHECK_SIZEOF(SLdrScriptConditionHealth, 0x18);
