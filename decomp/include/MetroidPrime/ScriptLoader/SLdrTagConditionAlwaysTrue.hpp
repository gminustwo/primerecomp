#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITagCondition.hpp"

class CTagConditionAlwaysTrue;

struct SLdrTagConditionAlwaysTrue final : SLdrITagCondition {
  SLdrTagConditionAlwaysTrue();
  SLdrTagConditionAlwaysTrue(SLdrTagConditionAlwaysTrue&& other) = default;
  ~SLdrTagConditionAlwaysTrue() override;
  SLdrTagConditionAlwaysTrue& operator=(SLdrTagConditionAlwaysTrue&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITagCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrITagCondition >& self) const override;
  rstl::auto_ptr< CTagConditionAlwaysTrue > BuildTypedef(const rstl::rc_ptr< SLdrTagConditionAlwaysTrue >& self) const;

  static void Load(SLdrTagConditionAlwaysTrue& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTagConditionAlwaysTrue& from, SLdrTagConditionAlwaysTrue& to);
  static SLdrTagConditionAlwaysTrue MakeCopy(const SLdrTagConditionAlwaysTrue& from);
};
CHECK_SIZEOF(SLdrTagConditionAlwaysTrue, 0x8);
