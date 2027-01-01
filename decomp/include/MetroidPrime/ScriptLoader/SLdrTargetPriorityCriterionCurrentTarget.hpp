#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionCurrentTarget;

struct SLdrTargetPriorityCriterionCurrentTarget final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;

  SLdrTargetPriorityCriterionCurrentTarget();
  SLdrTargetPriorityCriterionCurrentTarget(SLdrTargetPriorityCriterionCurrentTarget&& other) = default;
  ~SLdrTargetPriorityCriterionCurrentTarget() override;
  SLdrTargetPriorityCriterionCurrentTarget& operator=(SLdrTargetPriorityCriterionCurrentTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionCurrentTarget > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionCurrentTarget >& self) const;

  static void Load(SLdrTargetPriorityCriterionCurrentTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionCurrentTarget& from, SLdrTargetPriorityCriterionCurrentTarget& to);
  static SLdrTargetPriorityCriterionCurrentTarget MakeCopy(const SLdrTargetPriorityCriterionCurrentTarget& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionCurrentTarget, 0x10);
