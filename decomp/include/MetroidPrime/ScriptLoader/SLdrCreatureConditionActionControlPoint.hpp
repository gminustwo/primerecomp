#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionActionControlPoint;

struct SLdrCreatureConditionActionControlPoint final : SLdrICreatureCondition {
  CStringCRC32 mActionTag;

  SLdrCreatureConditionActionControlPoint();
  SLdrCreatureConditionActionControlPoint(SLdrCreatureConditionActionControlPoint&& other) = default;
  ~SLdrCreatureConditionActionControlPoint() override;
  SLdrCreatureConditionActionControlPoint& operator=(SLdrCreatureConditionActionControlPoint&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionActionControlPoint > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionActionControlPoint >& self) const;

  static void Load(SLdrCreatureConditionActionControlPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionActionControlPoint& from, SLdrCreatureConditionActionControlPoint& to);
  static SLdrCreatureConditionActionControlPoint MakeCopy(const SLdrCreatureConditionActionControlPoint& from);
};
CHECK_SIZEOF(SLdrCreatureConditionActionControlPoint, 0x10);
