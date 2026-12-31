#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionAiming;

struct SLdrCreatureConditionAiming final : SLdrICreatureCondition {
  float mMinTime;

  SLdrCreatureConditionAiming();
  SLdrCreatureConditionAiming(SLdrCreatureConditionAiming&& other) = default;
  ~SLdrCreatureConditionAiming() override;
  SLdrCreatureConditionAiming& operator=(SLdrCreatureConditionAiming&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionAiming > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionAiming >& self) const;

  static void Load(SLdrCreatureConditionAiming& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionAiming& from, SLdrCreatureConditionAiming& to);
  static SLdrCreatureConditionAiming MakeCopy(const SLdrCreatureConditionAiming& from);
};
CHECK_SIZEOF(SLdrCreatureConditionAiming, 0x10);
