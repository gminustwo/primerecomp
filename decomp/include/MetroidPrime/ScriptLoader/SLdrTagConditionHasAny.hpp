#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITagCondition.hpp"

class CTagConditionHasAny;

struct SLdrTagConditionHasAny final : SLdrITagCondition {
  TSLdrVector< CDataEnumValue > mTags;
  bool mInvert;

  SLdrTagConditionHasAny();
  SLdrTagConditionHasAny(SLdrTagConditionHasAny&& other) = default;
  ~SLdrTagConditionHasAny() override;
  SLdrTagConditionHasAny& operator=(SLdrTagConditionHasAny&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITagCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrITagCondition >& self) const override;
  rstl::auto_ptr< CTagConditionHasAny > BuildTypedef(const rstl::rc_ptr< SLdrTagConditionHasAny >& self) const;

  static void Load(SLdrTagConditionHasAny& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTagConditionHasAny& from, SLdrTagConditionHasAny& to);
  static SLdrTagConditionHasAny MakeCopy(const SLdrTagConditionHasAny& from);
};
CHECK_SIZEOF(SLdrTagConditionHasAny, 0x38);
