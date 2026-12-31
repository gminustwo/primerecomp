#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

class CScriptConditionLineOfSight;

struct SLdrScriptConditionLineOfSight final : SLdrIScriptCondition {
  float mMinTime;

  SLdrScriptConditionLineOfSight();
  SLdrScriptConditionLineOfSight(SLdrScriptConditionLineOfSight&& other) = default;
  ~SLdrScriptConditionLineOfSight() override;
  SLdrScriptConditionLineOfSight& operator=(SLdrScriptConditionLineOfSight&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionLineOfSight > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionLineOfSight >& self) const;

  static void Load(SLdrScriptConditionLineOfSight& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionLineOfSight& from, SLdrScriptConditionLineOfSight& to);
  static SLdrScriptConditionLineOfSight MakeCopy(const SLdrScriptConditionLineOfSight& from);
};
CHECK_SIZEOF(SLdrScriptConditionLineOfSight, 0x10);
