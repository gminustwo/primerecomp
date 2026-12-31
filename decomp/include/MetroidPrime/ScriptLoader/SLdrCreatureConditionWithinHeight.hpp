#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionWithinHeight;

struct SLdrCreatureConditionWithinHeight final : SLdrICreatureCondition {
  float mMinAbove;
  float mMaxAbove;
  float mMinBelow;
  float mMaxBelow;
  bool mCheckAbove;
  bool mCheckBelow;

  SLdrCreatureConditionWithinHeight();
  SLdrCreatureConditionWithinHeight(SLdrCreatureConditionWithinHeight&& other) = default;
  ~SLdrCreatureConditionWithinHeight() override;
  SLdrCreatureConditionWithinHeight& operator=(SLdrCreatureConditionWithinHeight&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionWithinHeight > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionWithinHeight >& self) const;

  static void Load(SLdrCreatureConditionWithinHeight& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionWithinHeight& from, SLdrCreatureConditionWithinHeight& to);
  static SLdrCreatureConditionWithinHeight MakeCopy(const SLdrCreatureConditionWithinHeight& from);
};
CHECK_SIZEOF(SLdrCreatureConditionWithinHeight, 0x20);
