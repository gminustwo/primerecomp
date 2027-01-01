#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionScriptedOverride;

struct SLdrTargetPriorityCriterionScriptedOverride final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mPriority2;
  SLdrTargetPriorityCriterionCommonData mPriority1;

  SLdrTargetPriorityCriterionScriptedOverride();
  SLdrTargetPriorityCriterionScriptedOverride(SLdrTargetPriorityCriterionScriptedOverride&& other) = default;
  ~SLdrTargetPriorityCriterionScriptedOverride() override;
  SLdrTargetPriorityCriterionScriptedOverride& operator=(SLdrTargetPriorityCriterionScriptedOverride&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionScriptedOverride > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionScriptedOverride >& self) const;

  static void Load(SLdrTargetPriorityCriterionScriptedOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionScriptedOverride& from, SLdrTargetPriorityCriterionScriptedOverride& to);
  static SLdrTargetPriorityCriterionScriptedOverride MakeCopy(const SLdrTargetPriorityCriterionScriptedOverride& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionScriptedOverride, 0x10);
